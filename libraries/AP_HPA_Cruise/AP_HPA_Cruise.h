/*
  AP_HPA_Cruise - wrapper for Simulink-generated HPA (Human-Powered Aircraft)
  cruise controller. Encapsulates the Mode2_Cruise Embedded Coder class and
  provides an ArduPilot-friendly interface.

  This controller features:
    - Pitch command derived from airspeed error (V_ref = 7.623 m/s)
    - Yaw/roll coupling via rudder (direction-rudder-coupled control)
    - Discrete-time with variable sampling (Ts from input)
 */

#pragma once

#include <AP_Common/AP_Common.h>
#include <AP_Math/AP_Math.h>
#include "Mode2_Cruise.h"

class AP_HPA_Cruise {
public:
    AP_HPA_Cruise();

    /* Do not allow copies */
    CLASS_NO_COPY(AP_HPA_Cruise);

    // enable the controller (resets integrators on enable edge)
    void enable();

    // disable the controller (holds last output)
    void disable();

    // return true if controller is enabled
    bool enabled() const { return _enabled; }

    // main step function - call at loop rate
    // Must call set_* methods before this to fill inputs
    void update();

    // --- setters for controller inputs ---
    void set_airspeed(float airspeed_mps) { _input.TAS = airspeed_mps; }
    void set_yaw(float yaw_deg)           { _input.Yaw = yaw_deg; }
    void set_gyro(const Vector3f &gyro);    // gyro in rad/s
    void set_dt(float dt_s)               { _input.Ts = dt_s; }
    //参考值均为弧度制
    // heading_rad: heading in rad
    void set_heading_ref(float heading_rad) { _input.u[0] = heading_rad; }
    // pitch_rad: pitch trim offset in radians. Controller: pitch_cmd -= u[1]
    // Negative → nose up, Positive → nose down. Saturation is ±0.1047 rad (±6°).
    void set_pitch_ref(float pitch_rad)    { _input.u[1] = pitch_rad; }
    // roll_rad: roll trim offset in radians (currently unused, Rollb forced to 0)
    void set_roll_ref(float roll_rad)      { _input.u[2] = roll_rad; }

    // --- getters for controller outputs ---
    // Returns ±1.0 normalized servo command
    float get_pitch_cmd() const { return float(_output.Pitchb); }
    float get_yaw_cmd()   const { return float(_output.Yawb); }
    float get_roll_cmd()  const { return float(_output.Rollb); }

    // --- getters for debugging ---
    //调试用getter函数
    Mode2_Cruise get_controller() const { return _controller;}
private:
    Mode2_Cruise _controller;
    Mode2_Cruise::ExtU_Mode2_Cruise_T _input;
    Mode2_Cruise::ExtY_Mode2_Cruise_T _output;
    bool _enabled;
};
