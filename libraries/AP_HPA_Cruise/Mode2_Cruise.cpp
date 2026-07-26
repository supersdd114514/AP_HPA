//
// File: Mode2_Cruise.cpp
//
// Code generated for Simulink model 'Mode2_Cruise'.
//
// Model version                  : 6.1292
// Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
// C/C++ source code generated on : Sat Jul 11 22:20:18 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "Mode2_Cruise.h"
#include "rtwtypes.h"

// Model step function
//单步循环
void Mode2_Cruise::step()
{
  real_T rtb_IntegralGain_l;
  //偏航
  real_T rtb_Integrator_d;
  real_T rtb_Integrator_g;
  real_T rtb_Integrator_ke;

  // Outputs for Enabled SubSystem: '<Root>/Mode2_Cruise' incorporates:
  //   EnablePort: '<S1>/Enable'

  // Inport: '<Root>/Enable'
  //满足使能条件
  if (Mode2_Cruise_U.Enable > 0) {
    //若上一刻未启用，则归零积分器并标记为启用
    if (!Mode2_Cruise_DW.Mode2_Cruise_MODE) {
      // InitializeConditions for DiscreteIntegrator: '<S41>/Integrator'
      Mode2_Cruise_DW.Integrator_DSTATE = 0.0;

      // InitializeConditions for DiscreteIntegrator: '<S93>/Integrator'
      Mode2_Cruise_DW.Integrator_DSTATE_d = 0.0;

      // InitializeConditions for DiscreteIntegrator: '<S252>/Integrator'
      Mode2_Cruise_DW.Integrator_DSTATE_c = 0.0;

      // InitializeConditions for DiscreteIntegrator: '<S148>/Integrator'
      Mode2_Cruise_DW.Integrator_DSTATE_n = 0.0;

      // InitializeConditions for DiscreteIntegrator: '<S200>/Integrator'
      Mode2_Cruise_DW.Integrator_DSTATE_e = 0.0;
      Mode2_Cruise_DW.Mode2_Cruise_MODE = true;
    }

    // Sum: '<S2>/Sum7' incorporates:
    //   Gain: '<S2>/Gain5'
    //   Inport: '<Root>/Yaw'
    //   Inport: '<Root>/�� �� ��'
    //求出偏航误差
    rtb_Integrator_d = 0.069813170079773182 * Mode2_Cruise_U.Yaw -
      Mode2_Cruise_U.u[0];

    // Sum: '<S2>/Sum8' incorporates:
    //   DiscreteIntegrator: '<S41>/Integrator'
    //   Gain: '<S46>/Proportional Gain'
    //   Inport: '<Root>/pqr_WithWind'
    //   Sum: '<S50>/Sum'
    //横侧向外环，得出期望滚转角速度误差
    rtb_Integrator_g = (0.42538786311576 * rtb_Integrator_d +
                        Mode2_Cruise_DW.Integrator_DSTATE) -
      Mode2_Cruise_U.pqr_WithWind[0];

    // Sum: '<S102>/Sum' incorporates:
    //   DiscreteIntegrator: '<S93>/Integrator'
    //   Gain: '<S98>/Proportional Gain'
    //横侧向内环，得出归一化方向舵偏角
    Mode2_Cruise_Y.Yawb = 3.50060553781646 * rtb_Integrator_g +
      Mode2_Cruise_DW.Integrator_DSTATE_d;

    // Saturate: '<S2>/Saturation7'
    //归一化方向舵偏角饱和限制
    if (Mode2_Cruise_Y.Yawb > 1.0) {
      // Sum: '<S102>/Sum' incorporates:
      //   Outport: '<Root>/Yawb'
      //   Saturate: '<S2>/Saturation6'

      Mode2_Cruise_Y.Yawb = 1.0;
    } else if (Mode2_Cruise_Y.Yawb < -1.0) {
      // Sum: '<S102>/Sum' incorporates:
      //   Outport: '<Root>/Yawb'
      //   Saturate: '<S2>/Saturation6'

      Mode2_Cruise_Y.Yawb = -1.0;
    }

    // End of Saturate: '<S2>/Saturation7'

    // Gain: '<S38>/Integral Gain'
    //横侧向外环误差积分增加量
    rtb_IntegralGain_l = 0.00165164493119486 * rtb_Integrator_d;

    // Gain: '<S3>/Gain1' incorporates:
    //   Constant: '<S3>/V_ref'
    //   DiscreteIntegrator: '<S252>/Integrator'
    //   Gain: '<S257>/Proportional Gain'
    //   Inport: '<Root>/TAS'
    //   Sum: '<S261>/Sum'
    //   Sum: '<S3>/Sum2'
    //纵向外环，得出期望俯仰角
    rtb_Integrator_d = -((7.623 - Mode2_Cruise_U.TAS) * 0.0676 +
                         Mode2_Cruise_DW.Integrator_DSTATE_c);

    // Saturate: '<S3>/Saturation1'
    //期望俯仰角饱和限制，+-6deg
    if (rtb_Integrator_d > 0.10471975511965977) {
      rtb_Integrator_d = 0.10471975511965977;
    } else if (rtb_Integrator_d < -0.10471975511965977) {
      rtb_Integrator_d = -0.10471975511965977;
    }

    // Sum: '<S3>/Sum4' incorporates:
    //   Inport: '<Root>/�� �� ��'
    //   Saturate: '<S3>/Saturation1'
    //期望俯仰角误差
    rtb_Integrator_d -= Mode2_Cruise_U.u[1];

    // Sum: '<S3>/Sum5' incorporates:
    //   DiscreteIntegrator: '<S148>/Integrator'
    //   Gain: '<S153>/Proportional Gain'
    //   Inport: '<Root>/pqr_WithWind'
    //   Sum: '<S157>/Sum'
    //纵向内环，得出期望俯仰角速率误差
    rtb_Integrator_ke = (4.12777560617973 * rtb_Integrator_d +
                         Mode2_Cruise_DW.Integrator_DSTATE_n) -
      Mode2_Cruise_U.pqr_WithWind[1];

    // Sum: '<S209>/Sum' incorporates:
    //   DiscreteIntegrator: '<S200>/Integrator'
    //   Gain: '<S205>/Proportional Gain'
    //纵向最内环，得出归一化升降舵偏角
    Mode2_Cruise_Y.Pitchb = 20 * rtb_Integrator_ke +
      Mode2_Cruise_DW.Integrator_DSTATE_e;
      
    //归一化升降舵偏角饱和限制
    // Saturate: '<S3>/Saturation2'
    if (Mode2_Cruise_Y.Pitchb > 1.0) {
      // Sum: '<S209>/Sum' incorporates:
      //   Outport: '<Root>/Pitchb'

      Mode2_Cruise_Y.Pitchb = 1.0;
    } else if (Mode2_Cruise_Y.Pitchb < -1.0) {
      // Sum: '<S209>/Sum' incorporates:
      //   Outport: '<Root>/Pitchb'

      Mode2_Cruise_Y.Pitchb = -1.0;
    }

    // End of Saturate: '<S3>/Saturation2'

    // Outport: '<Root>/Rollb' incorporates:
    //   Constant: '<S1>/roll_cmd_zero'
    //   SignalConversion generated from: '<S1>/roll_cmd_zero'
    //副翼舵偏角置零
    Mode2_Cruise_Y.Rollb = 0.0;

    // Update for DiscreteIntegrator: '<S41>/Integrator'
    //横侧向外环积分器更新
    Mode2_Cruise_DW.Integrator_DSTATE += Mode2_Cruise_U.Ts * rtb_IntegralGain_l;

    // Update for DiscreteIntegrator: '<S93>/Integrator' incorporates:
    //   Gain: '<S90>/Integral Gain'
    //横侧向内环积分器更新
    Mode2_Cruise_DW.Integrator_DSTATE_d += 35.0949126127544 * rtb_Integrator_g *
      Mode2_Cruise_U.Ts;

    // Update for DiscreteIntegrator: '<S252>/Integrator' incorporates:
    //   Constant: '<S3>/V_ref'
    //   Gain: '<S249>/Integral Gain'
    //   Inport: '<Root>/TAS'
    //   Sum: '<S3>/Sum2'
    //纵向外环积分器更新
    Mode2_Cruise_DW.Integrator_DSTATE_c += (7.623 - Mode2_Cruise_U.TAS) * 0.02
      * Mode2_Cruise_U.Ts;

    // Update for DiscreteIntegrator: '<S148>/Integrator' incorporates:
    //   Gain: '<S145>/Integral Gain'
    //纵向内环积分器更新
    Mode2_Cruise_DW.Integrator_DSTATE_n += 0.302900781582454 * rtb_Integrator_d *
      Mode2_Cruise_U.Ts;

    // Update for DiscreteIntegrator: '<S200>/Integrator' incorporates:
    //   Gain: '<S197>/Integral Gain'
    //纵向最内环积分器更新
    Mode2_Cruise_DW.Integrator_DSTATE_e += 150 * rtb_Integrator_ke * Mode2_Cruise_U.Ts;

    //纵向最内环积分器饱和限制
    if (Mode2_Cruise_DW.Integrator_DSTATE_e > 1.5) 
      Mode2_Cruise_DW.Integrator_DSTATE_e = 1.5;
    else if (Mode2_Cruise_DW.Integrator_DSTATE_e < -1.5)
      Mode2_Cruise_DW.Integrator_DSTATE_e = -1.5;
  } else {//使能条件未触发时
    Mode2_Cruise_DW.Mode2_Cruise_MODE = false;
  }
  // End of Inport: '<Root>/Enable'
  // End of Outputs for SubSystem: '<Root>/Mode2_Cruise'
}

// Model initialize function
void Mode2_Cruise::initialize()
{
  // (no initialization code required)
}

// Model terminate function
void Mode2_Cruise::terminate()
{
  // (no terminate code required)
}

const char_T* Mode2_Cruise::RT_MODEL_Mode2_Cruise_T::getErrorStatus() const
{
  return (errorStatus);
}

void Mode2_Cruise::RT_MODEL_Mode2_Cruise_T::setErrorStatus(const char_T* const
  volatile aErrorStatus)
{
  (errorStatus = aErrorStatus);
}

// Constructor
Mode2_Cruise::Mode2_Cruise() :
  Mode2_Cruise_U(),
  Mode2_Cruise_Y(),
  Mode2_Cruise_DW(),
  Mode2_Cruise_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
Mode2_Cruise::~Mode2_Cruise()
{
  // Currently there is no destructor body generated.
}

// Real-Time Model get method
Mode2_Cruise::RT_MODEL_Mode2_Cruise_T * Mode2_Cruise::getRTM()
{
  return (&Mode2_Cruise_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
