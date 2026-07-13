#include "mode.h"
#include "Plane.h"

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

    // Enable the HPA cruise controller
    plane.hpa_cruise.enable();

    // Initial heading reference from GPS ground course
    locked_heading_cd = plane.gps.ground_course_cd();

    return true;
}

void ModeCruise::_exit()
{
    // Disable the HPA cruise controller (resets integrators on next enable)
    plane.hpa_cruise.disable();
}

void ModeCruise::update()
{
    /*
      heading lock/unlock logic (same as original CRUISE):
      Roll or rudder stick input unlocks heading immediately.
      Heading re-locks in navigate() after 0.5s of zero input.
     */
    if (plane.channel_roll->get_control_in() != 0 || plane.channel_rudder->get_control_in() != 0) {
        locked_heading = false;
        lock_timer_ms = 0;
    }

    // --- Get sensor data ---
    float airspeed;
    if (!plane.ahrs.airspeed_EAS(airspeed)) {
        // Fallback to smoothed estimate
        airspeed = MAX(plane.smoothed_airspeed, 0.1f);
    }

    const float yaw_deg = degrees(plane.ahrs.get_yaw_rad());

    // --- Fill HPA controller inputs ---
    plane.hpa_cruise.set_airspeed(airspeed);
    plane.hpa_cruise.set_yaw(yaw_deg);
    plane.hpa_cruise.set_gyro(plane.ahrs.get_gyro());
    plane.hpa_cruise.set_dt(AP::scheduler().get_loop_period_s());

    // Heading reference
    if (locked_heading) {
        plane.hpa_cruise.set_heading_ref(locked_heading_cd * 0.01f); // centidegrees → degrees
    }

    // Pitch reference: small offset from pitch stick when active
    const float pitch_stick = plane.channel_pitch->norm_input();
    if (fabsf(pitch_stick) > 0.05f) {
        // Allow pilot to adjust pitch target slightly
        plane.hpa_cruise.set_pitch_ref(pitch_stick * 0.1f);
    } else {
        plane.hpa_cruise.set_pitch_ref(0.0f);
    }

    // --- Execute one controller step ---
    plane.hpa_cruise.update();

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
    if (!locked_heading) {
        const float roll_stick = plane.channel_roll->norm_input();
        if (fabsf(roll_stick) > 0.05f) {
            yaw_cmd = roll_stick; // direct pilot rudder command
        }
    }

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
        lock_timer_ms == 0) {
        // user wants to lock the heading - start the timer
        lock_timer_ms = millis();
    }
    if (lock_timer_ms != 0 &&
        (millis() - lock_timer_ms) > 500) {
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
