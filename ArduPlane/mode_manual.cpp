#include "mode.h"
#include "Plane.h"
#include <stdio.h>
#include <time.h>

void ModeManual::update()
{
    SRV_Channels::set_output_scaled(SRV_Channel::k_aileron, plane.roll_in_expo(false));
    SRV_Channels::set_output_scaled(SRV_Channel::k_elevator, plane.pitch_in_expo(false));
    output_rudder_and_steering(plane.rudder_in_expo(false));

    const float throttle = plane.get_throttle_input(true);
    SRV_Channels::set_output_scaled(SRV_Channel::k_throttle, throttle);

    plane.nav_roll_cd = ahrs.roll_sensor;
    plane.nav_pitch_cd = ahrs.pitch_sensor;

    // 写入调试日志
    manual_log_write();
}

void ModeManual::run()
{
    reset_controllers();
}

// true if throttle min/max limits should be applied
bool ModeManual::use_throttle_limits() const
{
#if HAL_QUADPLANE_ENABLED
    if (quadplane.available() && quadplane.option_is_set(QuadPlane::Option::IDLE_GOV_MANUAL)) {
        return true;
    }
#endif
    return false;
}

bool ModeManual::_enter()
{
    manual_log_open();
    return true;
}

void ModeManual::_exit()
{
    manual_log_close();
}

void ModeManual::manual_log_open()
{
    if (logPtr != NULL) {
        return;
    }

    // 创建日志文件名
    // 获取本机时间
    time_t rawtime;
    struct tm timeinfo;
    time(&rawtime);
    localtime_r(&rawtime, &timeinfo);

    // 格式化时间为文件名
    char filename[64];
    strftime(filename, sizeof(filename), "Manual_Log/%Y%m%d_%H%M%S.txt", &timeinfo);

    // 创建并打开该日志文件
    logPtr = fopen(filename, "w");
    if (logPtr == NULL) {
        printf("Failed to open manual log file: %s\n", filename);
    }
}

void ModeManual::manual_log_write()
{
    if (logPtr == NULL) {
        return;
    }

    // --- 空速获取（与 mode_cruise 保持一致） ---
    float airspeed;
    if (!plane.ahrs.airspeed_EAS(airspeed)) {
        airspeed = MAX(plane.smoothed_airspeed, 0.1f);
    }

    // --- 三轴角度（弧度） ---
    const float roll_rad = plane.ahrs.get_roll_rad();
    const float pitch_rad = plane.ahrs.get_pitch_rad();
    const float yaw_rad = plane.ahrs.get_yaw_rad();

    // --- 陀螺仪角速度 ---
    const Vector3f gyro = plane.ahrs.get_gyro();

    // --- 写入日志 ---
    fprintf(logPtr, "Time:%f\n", AP_HAL::millis() / 1000.0f);
    fprintf(logPtr, "Airspeed:%f\n", airspeed);
    fprintf(logPtr, "Attitude(rad):roll:%f pitch:%f yaw:%f\n", roll_rad, pitch_rad, yaw_rad);
    fprintf(logPtr, "Gyro(rad/s):p:%f q:%f r:%f\n", gyro.x, gyro.y, gyro.z);

    // 判断空速来源
    float eas_test;
    if (plane.ahrs.airspeed_EAS(eas_test)) {
        fprintf(logPtr, "AirspeedSource:EAS\n\n");
    } else {
        fprintf(logPtr, "AirspeedSource:Smoothed\n\n");
    }
}

void ModeManual::manual_log_close()
{
    if (logPtr != NULL) {
        fclose(logPtr);
        logPtr = NULL;
    }
}
