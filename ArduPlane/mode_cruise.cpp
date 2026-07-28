#include "mode.h"
#include "Plane.h"
#include <time.h>
/*
  CRUISE mode for HPA (Human-Powered Aircraft) with direction-rudder-coupled control.

  Uses the Simulink-generated Mode2_Cruise controller which features:
    - Pitch command derived from airspeed error (V_ref = 7.623 m/s)
    - Yaw/roll coupling via rudder (roll command = 0, ailerons centered)
    - Discrete-time PID with variable sampling (dt from scheduler)

  Stick mixing (Decision B):
    - Heading lock/unlock follows original CRUISE behavior
    - When heading unlocked, roll stick gives direct rudder control
    - 0.5s after sticks released, heading re-locks automatically
 */

bool ModeCruise::_enter()
{
    locked_heading = false;
    lock_timer_ms = 0;

#if HAL_SOARING_ENABLED
    // for ArduSoar soaring_controller
    plane.g2.soaring_controller.init_cruising();
#endif

    // Enable the HPA cruise controller (resets integrators on enable edge)
    plane.hpa_cruise.enable();

    // Initial heading reference from GPS ground course
    locked_heading_cd = plane.gps.ground_course_cd();
    // Pre-load the heading reference so u[0] is not zero on first step
    plane.hpa_cruise.set_heading_ref(locked_heading_cd * 0.01f);

    cruise_log_open();

    return true;
}

void ModeCruise::_exit()
{
    // Disable the HPA cruise controller (resets integrators on next enable)
    plane.hpa_cruise.disable();
    cruise_log_close();
}

void ModeCruise::update() // 核心循环函数
{
    /*
      heading lock/unlock logic (same as original CRUISE):
      Roll or rudder stick input unlocks heading immediately.
      Heading re-locks in navigate() after 0.5s of zero input.
      有副翼或方向舵信号时打开航向锁
     */
    if (plane.channel_roll->get_control_in() != 0 || plane.channel_rudder->get_control_in() != 0)
    {
        locked_heading = false;
        lock_timer_ms = 0;
    }

    /*
    --- Get sensor data ---
    ---- 获取传感器数据 ----
    */
    static float airspeed=0,airspeed_last=airspeed;

    // 若EAS空速获取失败则使用备用值，0.1为最小有效值
    if (!plane.ahrs.airspeed_EAS(airspeed))
    {
        // Fallback to smoothed estimate
        airspeed = MAX(plane.smoothed_airspeed, 0.1f);
    }

    // 离散时间下的增长速率限制
    const float max_rate = 5.0f; // 最大变化率 m/s
    const float dt = AP::scheduler().get_loop_period_s();
    const float max_delta = max_rate * dt;
    if (airspeed_last > 0.1f) {
        airspeed = constrain_float(airspeed, airspeed_last - max_delta, airspeed_last + max_delta);
    }
    airspeed = MAX(airspeed, 0.1f);
    airspeed_last = airspeed;

    // --- Fill HPA controller inputs ---
    plane.hpa_cruise.set_airspeed(airspeed);
    plane.hpa_cruise.set_yaw(plane.channel_rudder->norm_input());
    plane.hpa_cruise.set_gyro(plane.ahrs.get_gyro());
    plane.hpa_cruise.set_dt(AP::scheduler().get_loop_period_s());

    //航向参考值设置
    const float yaw_ref = plane.ahrs.get_roll_rad();
    plane.hpa_cruise.set_heading_ref(yaw_ref);

    //俯仰参考值设置
    const float pitch_ref = plane.ahrs.get_pitch_rad();
    plane.hpa_cruise.set_pitch_ref(pitch_ref);

    //滚转参考值设置
    const float roll_ref = plane.ahrs.get_roll_rad();
    plane.hpa_cruise.set_roll_ref(roll_ref);

    // --- Execute one controller step ---
    plane.hpa_cruise.update();

    // 写入调试日志
    cruise_log_write(plane.hpa_cruise.get_controller());

    // --- Set nav_* for GCS display/debug (not used for control) ---
    plane.nav_pitch_cd = plane.hpa_cruise.get_pitch_cmd() * 4500.0f;
    plane.nav_roll_cd = 0;
}

void ModeCruise::run()
{
    // Bypass standard PID controllers: reset them and output directly
    reset_controllers();

    const float pitch_cmd = plane.hpa_cruise.get_pitch_cmd();
    float yaw_cmd = plane.hpa_cruise.get_yaw_cmd();

    /*
      Stick mixing: when heading is unlocked and roll stick active,
      pilot gets direct rudder control (matches original CRUISE
      "roll stick unlocks heading" behavior). The rudder is the
      primary directional control for this HPA configuration.
     */
    /*
        if (!locked_heading) {
        const float roll_stick = plane.channel_roll->norm_input();
        if (fabsf(roll_stick) > 0.05f) {
            yaw_cmd = roll_stick; // direct pilot rudder command
        }
    }
    */
    // Elevator: ±1.0 → ±4500 (ArduPilot servo range)
    SRV_Channels::set_output_scaled(SRV_Channel::k_elevator, pitch_cmd * 4500.0f);

    // Rudder and steering: direction-rudder-coupled yaw command
    output_rudder_and_steering(yaw_cmd * 4500.0f);

    // Ailerons centered (controller only uses rudder for lateral control)
    SRV_Channels::set_output_scaled(SRV_Channel::k_aileron, 0);

    // Throttle: pass through pilot input (human-powered aircraft)
    output_pilot_throttle();
}

/*
  handle CRUISE mode, locking heading to GPS course when we have
  sufficient ground speed, and no aileron or rudder input
 */
void ModeCruise::navigate()
{
    // check if we are moving in the direction of the front of the vehicle
    const int32_t ground_course_cd = plane.gps.ground_course_cd();
    const bool moving_forwards = fabsf(wrap_PI(cd_to_rad(ground_course_cd) - plane.ahrs.get_yaw_rad())) < M_PI_2;

    if (!locked_heading &&
        plane.channel_roll->get_control_in() == 0 &&
        plane.rudder_input() == 0 &&
        plane.gps.status() >= AP_GPS_FixType::FIX_2D &&
        plane.gps.ground_speed() >= GPS_GND_CRS_MIN_SPD &&
        moving_forwards &&
        lock_timer_ms == 0)
    {
        // user wants to lock the heading - start the timer
        lock_timer_ms = millis();
    }
    if (lock_timer_ms != 0 &&
        (millis() - lock_timer_ms) > 500)
    {
        // lock the heading after 0.5 seconds of zero heading input
        locked_heading = true;
        lock_timer_ms = 0;
        locked_heading_cd = ground_course_cd;
    }
}

bool ModeCruise::get_target_heading_cd(int32_t &target_heading) const
{
    target_heading = locked_heading_cd;
    return locked_heading;
}

void ModeCruise::cruise_log_open()
{
    if (logPtr != NULL)
        return;

    // 创建日志文件名
    // 获取本机时间
    time_t rawtime;
    struct tm timeinfo;
    time(&rawtime);
    localtime_r(&rawtime, &timeinfo);

    // 格式化时间为文件名
    char filename[64];
    strftime(filename, sizeof(filename), "Cruise_Log/%Y%m%d_%H%M%S.txt", &timeinfo);

    // 创建并打开该日志文件
    logPtr = fopen(filename, "w");
    if (logPtr == NULL)
        printf("Failed to open");
}

void ModeCruise::cruise_log_write(Mode2_Cruise controller)
{
    if (logPtr == NULL)
        return;
    fprintf(logPtr, "Time:%f\n", AP_HAL::millis() / 1000.0f);
    Mode2_Cruise::ExtU_Mode2_Cruise_T input = controller.getExternalInputs();
    Mode2_Cruise::DW_Mode2_Cruise_T integrator = controller.getInnerIntegrator();
    Mode2_Cruise::ExtY_Mode2_Cruise_T output = controller.getExternalOutputs();
    fprintf(logPtr, "ControllerInput:\n");
    fprintf(logPtr, "airspeed:%f pitch:%f yaw:%f\ngyro:p q r:%f %f %f ", input.TAS, input.u[1], input.Yaw , input.pqr_WithWind[0], input.pqr_WithWind[1], input.pqr_WithWind[2]);
    fprintf(logPtr, "dt:%f\n", input.Ts);
    fprintf(logPtr, "ControllerIntegrator:\n");
    fprintf(logPtr, "LongitudinalIntegrator:\n");
    fprintf(logPtr, "OutterLoop:%lf InnerLoop:%lf MostInnerLoop:%lf\n", integrator.Integrator_DSTATE_c, integrator.Integrator_DSTATE_n, integrator.Integrator_DSTATE_e);
    fprintf(logPtr, "LateralIntegrator:\n");
    fprintf(logPtr, "OutterLoop:%lf InnerLoop:%lf\n", integrator.Integrator_DSTATE, integrator.Integrator_DSTATE_d);
    fprintf(logPtr, "ControllerOutput:\n");
    fprintf(logPtr, "ElevatorNorm:%lf RollNorm:%lf RudderNorm:%lf\n", output.Pitchb, output.Rollb, output.Yawb);

    // 判断空速来源
    float eas_test;
    if (plane.ahrs.airspeed_EAS(eas_test)) {
        fprintf(logPtr, "AirspeedSource:EAS\n\n");
    } else {
        fprintf(logPtr, "AirspeedSource:Smoothed\n\n");
    }
}

void ModeCruise::cruise_log_close()
{
    if (logPtr != NULL)
    {
        fclose(logPtr);
        logPtr = NULL;
    }
}