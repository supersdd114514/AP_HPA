//
// File: Mode2_Cruise.h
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
#ifndef Mode2_Cruise_h_
#define Mode2_Cruise_h_
#include "rtwtypes.h"
#include "Mode2_Cruise_types.h"

// Class declaration for model Mode2_Cruise
class Mode2_Cruise
{
  // public data and function members
 public:
  // Block states (default storage) for system '<Root>'
  //积分器
  struct DW_Mode2_Cruise_T {
    real_T Integrator_DSTATE;          // '<S41>/Integrator'
    real_T Integrator_DSTATE_d;        // '<S93>/Integrator'
    real_T Integrator_DSTATE_c;        // '<S252>/Integrator'
    real_T Integrator_DSTATE_n;        // '<S148>/Integrator'
    real_T Integrator_DSTATE_e;        // '<S200>/Integrator'
    boolean_T Mode2_Cruise_MODE;       // '<Root>/Mode2_Cruise'
  };

  // External inputs (root inport signals with default storage)

  //外部输入
  struct ExtU_Mode2_Cruise_T {
    //BUS_AC 飞机状态总线
    real_T LonLatAlt_Abs[3];           // '<Root>/Lon Lat Alt_Abs'
    real_T XgYgAlt_Rel[3];             // '<Root>/Xg Yg Alt_Rel'
    real_T Vg[3];                      // '<Root>/Vg'
    real_T Xe[3];                      // '<Root>/Xe'
    real_T u[3];                       // '<Root>/�� �� ��'
    real_T DCM[9];                     // '<Root>/DCM'
    real_T Vb[3];                      // '<Root>/Vb'
    real_T pqr[3];                     // '<Root>/p q r'
    real_T pqr_dot[3];                 // '<Root>/p q r_dot'
    real_T Abb[3];                     // '<Root>/Abb'
    real_T Apilot[3];                  // '<Root>/Apilot'
    real_T Abg[3];                     // '<Root>/Abg'
    //FltParams 环境风校准后参数
    real_T Alpha;                      // '<Root>/Alpha'
    real_T Beta;                       // '<Root>/Beta'
    real_T TAS;                        // '<Root>/TAS'
    real_T Vb_WithWind[3];             // '<Root>/Vb_WithWind'
    real_T pqr_WithWind[3];            // '<Root>/pqr_WithWind'
    real_T X;                          // '<Root>/X'
    real_T Y;                          // '<Root>/Y'
    real_T Mach;                       // '<Root>/Mach'
    real_T Qbar;                       // '<Root>/Qbar'
    real_T Mach_Indicate;              // '<Root>/Mach_Indicate'
    real_T CAS;                        // '<Root>/CAS'
    //3AxesControl 三轴操控总线
    real_T Roll;                       // '<Root>/Roll'
    real_T Pitch;                      // '<Root>/Pitch'
    real_T Yaw;                        // '<Root>/Yaw'
    //ENG_BUS 引擎总线
    real_T Throttle;                   // '<Root>/Throttle'
    real_T F_A;                        // '<Root>/F_A'
    real_T prop;                       // '<Root>/prop'
    boolean_T u0ENGStart;              // '<Root>/10ENGStart'
    //BUS_F 力总线
    real_T F_Aero[3];                  // '<Root>/F_Aero'
    real_T F_ENG[3];                   // '<Root>/F_ENG'
    real_T F_G[3];                     // '<Root>/F_G'
    real_T F_Bodydrag[3];              // '<Root>/F_Bodydrag'
    //BUS_Env 环境总线
    real_T g[3];                       // '<Root>/g'
    real_T Ts;                         // '<Root>/Ts'
    real_T C_Sound;                    // '<Root>/C_Sound'
    real_T Ps;                         // '<Root>/Ps'
    real_T Rho;                        // '<Root>/Rho'
    real_T V_Wind[3];                  // '<Root>/V_Wind'
    real_T _Wind[3];                   // '<Root>/��_Wind'
    real_T Direction_Wind;             // '<Root>/Direction_Wind'
    //使能参数
    uint8_T Enable;                    // '<Root>/Enable'
  };

  // External outputs (root outports fed by signals with default storage)
  //外部输出  
  struct ExtY_Mode2_Cruise_T {
    real_T Pitchb;                     // '<Root>/Pitchb'
    real_T Rollb;                      // '<Root>/Rollb'
    real_T Yawb;                       // '<Root>/Yawb'
  };

  // Real-time Model Data Structure
  struct RT_MODEL_Mode2_Cruise_T {
    const char_T * volatile errorStatus;
    const char_T* getErrorStatus() const;
    void setErrorStatus(const char_T* const volatile aErrorStatus);
  };

  // Real-Time Model get method
  Mode2_Cruise::RT_MODEL_Mode2_Cruise_T * getRTM();

  // Root inports set method
  void setExternalInputs(const ExtU_Mode2_Cruise_T *pExtU_Mode2_Cruise_T)
  {
    Mode2_Cruise_U = *pExtU_Mode2_Cruise_T;
  }

  // Root outports get method
  const ExtY_Mode2_Cruise_T &getExternalOutputs() const
  {
    return Mode2_Cruise_Y;
  }

  // Debug output for integrators 调试用输出内部积分器
  const DW_Mode2_Cruise_T &getInnerIntegrator() const
  {
    return Mode2_Cruise_DW;
  }

  // Debug output for inputs 调试用输出输入信息
  const ExtU_Mode2_Cruise_T &getExternalInputs() const
  {
    return Mode2_Cruise_U;
  }

  // model initialize function
  static void initialize();

  // model step function
  void step();

  // model terminate function
  static void terminate();

  // Constructor
  Mode2_Cruise();

  // Destructor
  ~Mode2_Cruise();

  // private data and function members
 private:
  // External inputs
  ExtU_Mode2_Cruise_T Mode2_Cruise_U;

  // External outputs
  ExtY_Mode2_Cruise_T Mode2_Cruise_Y;

  // Block states
  DW_Mode2_Cruise_T Mode2_Cruise_DW;

  // Real-Time Model
  RT_MODEL_Mode2_Cruise_T Mode2_Cruise_M;
};

//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Note that this particular code originates from a subsystem build,
//  and has its own system numbers different from the parent model.
//  Refer to the system hierarchy for this subsystem below, and use the
//  MATLAB hilite_system command to trace the generated code back
//  to the parent model.  For example,
//
//  hilite_system('Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise')    - opens subsystem Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise
//  hilite_system('Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Kp') - opens and selects block Kp
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 'Simu_Model_260511_windanalysis/HPA_Control_System'
//  '<S1>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise'
//  '<S2>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise'
//  '<S3>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise'
//  '<S4>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/SigExtract'
//  '<S5>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller'
//  '<S6>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3'
//  '<S7>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Anti-windup'
//  '<S8>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/D Gain'
//  '<S9>'   : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/External Derivative'
//  '<S10>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Filter'
//  '<S11>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Filter ICs'
//  '<S12>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/I Gain'
//  '<S13>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Ideal P Gain'
//  '<S14>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Ideal P Gain Fdbk'
//  '<S15>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Integrator'
//  '<S16>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Integrator ICs'
//  '<S17>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/N Copy'
//  '<S18>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/N Gain'
//  '<S19>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/P Copy'
//  '<S20>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Parallel P Gain'
//  '<S21>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Reset Signal'
//  '<S22>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Saturation'
//  '<S23>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Saturation Fdbk'
//  '<S24>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Sum'
//  '<S25>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Sum Fdbk'
//  '<S26>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Tracking Mode'
//  '<S27>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Tracking Mode Sum'
//  '<S28>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Tsamp - Integral'
//  '<S29>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Tsamp - Ngain'
//  '<S30>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/postSat Signal'
//  '<S31>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/preInt Signal'
//  '<S32>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/preSat Signal'
//  '<S33>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Anti-windup/Passthrough'
//  '<S34>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/D Gain/Disabled'
//  '<S35>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/External Derivative/Disabled'
//  '<S36>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Filter/Disabled'
//  '<S37>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Filter ICs/Disabled'
//  '<S38>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/I Gain/Internal Parameters'
//  '<S39>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Ideal P Gain/Passthrough'
//  '<S40>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Ideal P Gain Fdbk/Disabled'
//  '<S41>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Integrator/Discrete'
//  '<S42>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Integrator ICs/Internal IC'
//  '<S43>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/N Copy/Disabled wSignal Specification'
//  '<S44>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/N Gain/Disabled'
//  '<S45>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/P Copy/Disabled'
//  '<S46>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Parallel P Gain/Internal Parameters'
//  '<S47>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Reset Signal/Disabled'
//  '<S48>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Saturation/Passthrough'
//  '<S49>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Saturation Fdbk/Disabled'
//  '<S50>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Sum/Sum_PI'
//  '<S51>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Sum Fdbk/Disabled'
//  '<S52>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Tracking Mode/Disabled'
//  '<S53>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Tracking Mode Sum/Passthrough'
//  '<S54>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Tsamp - Integral/TsSignalSpecification'
//  '<S55>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/Tsamp - Ngain/Passthrough'
//  '<S56>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/postSat Signal/Forward_Path'
//  '<S57>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/preInt Signal/Internal PreInt'
//  '<S58>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller/preSat Signal/Forward_Path'
//  '<S59>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Anti-windup'
//  '<S60>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/D Gain'
//  '<S61>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/External Derivative'
//  '<S62>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Filter'
//  '<S63>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Filter ICs'
//  '<S64>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/I Gain'
//  '<S65>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Ideal P Gain'
//  '<S66>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Ideal P Gain Fdbk'
//  '<S67>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Integrator'
//  '<S68>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Integrator ICs'
//  '<S69>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/N Copy'
//  '<S70>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/N Gain'
//  '<S71>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/P Copy'
//  '<S72>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Parallel P Gain'
//  '<S73>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Reset Signal'
//  '<S74>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Saturation'
//  '<S75>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Saturation Fdbk'
//  '<S76>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Sum'
//  '<S77>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Sum Fdbk'
//  '<S78>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Tracking Mode'
//  '<S79>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Tracking Mode Sum'
//  '<S80>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Tsamp - Integral'
//  '<S81>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Tsamp - Ngain'
//  '<S82>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/postSat Signal'
//  '<S83>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/preInt Signal'
//  '<S84>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/preSat Signal'
//  '<S85>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Anti-windup/Passthrough'
//  '<S86>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/D Gain/Disabled'
//  '<S87>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/External Derivative/Disabled'
//  '<S88>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Filter/Disabled'
//  '<S89>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Filter ICs/Disabled'
//  '<S90>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/I Gain/Internal Parameters'
//  '<S91>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Ideal P Gain/Passthrough'
//  '<S92>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Ideal P Gain Fdbk/Disabled'
//  '<S93>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Integrator/Discrete'
//  '<S94>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Integrator ICs/Internal IC'
//  '<S95>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/N Copy/Disabled wSignal Specification'
//  '<S96>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/N Gain/Disabled'
//  '<S97>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/P Copy/Disabled'
//  '<S98>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Parallel P Gain/Internal Parameters'
//  '<S99>'  : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Reset Signal/Disabled'
//  '<S100>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Saturation/Passthrough'
//  '<S101>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Saturation Fdbk/Disabled'
//  '<S102>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Sum/Sum_PI'
//  '<S103>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Sum Fdbk/Disabled'
//  '<S104>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Tracking Mode/Disabled'
//  '<S105>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Tracking Mode Sum/Passthrough'
//  '<S106>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Tsamp - Integral/TsSignalSpecification'
//  '<S107>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/Tsamp - Ngain/Passthrough'
//  '<S108>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/postSat Signal/Forward_Path'
//  '<S109>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/preInt Signal/Internal PreInt'
//  '<S110>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Lateral_Cruise/PID Controller3/preSat Signal/Forward_Path'
//  '<S111>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller'
//  '<S112>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1'
//  '<S113>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2'
//  '<S114>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Anti-windup'
//  '<S115>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/D Gain'
//  '<S116>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/External Derivative'
//  '<S117>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Filter'
//  '<S118>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Filter ICs'
//  '<S119>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/I Gain'
//  '<S120>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Ideal P Gain'
//  '<S121>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Ideal P Gain Fdbk'
//  '<S122>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Integrator'
//  '<S123>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Integrator ICs'
//  '<S124>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/N Copy'
//  '<S125>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/N Gain'
//  '<S126>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/P Copy'
//  '<S127>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Parallel P Gain'
//  '<S128>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Reset Signal'
//  '<S129>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Saturation'
//  '<S130>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Saturation Fdbk'
//  '<S131>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Sum'
//  '<S132>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Sum Fdbk'
//  '<S133>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Tracking Mode'
//  '<S134>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Tracking Mode Sum'
//  '<S135>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Tsamp - Integral'
//  '<S136>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Tsamp - Ngain'
//  '<S137>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/postSat Signal'
//  '<S138>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/preInt Signal'
//  '<S139>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/preSat Signal'
//  '<S140>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Anti-windup/Passthrough'
//  '<S141>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/D Gain/Disabled'
//  '<S142>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/External Derivative/Disabled'
//  '<S143>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Filter/Disabled'
//  '<S144>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Filter ICs/Disabled'
//  '<S145>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/I Gain/Internal Parameters'
//  '<S146>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Ideal P Gain/Passthrough'
//  '<S147>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Ideal P Gain Fdbk/Disabled'
//  '<S148>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Integrator/Discrete'
//  '<S149>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Integrator ICs/Internal IC'
//  '<S150>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/N Copy/Disabled wSignal Specification'
//  '<S151>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/N Gain/Disabled'
//  '<S152>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/P Copy/Disabled'
//  '<S153>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Parallel P Gain/Internal Parameters'
//  '<S154>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Reset Signal/Disabled'
//  '<S155>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Saturation/Passthrough'
//  '<S156>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Saturation Fdbk/Disabled'
//  '<S157>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Sum/Sum_PI'
//  '<S158>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Sum Fdbk/Disabled'
//  '<S159>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Tracking Mode/Disabled'
//  '<S160>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Tracking Mode Sum/Passthrough'
//  '<S161>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Tsamp - Integral/TsSignalSpecification'
//  '<S162>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/Tsamp - Ngain/Passthrough'
//  '<S163>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/postSat Signal/Forward_Path'
//  '<S164>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/preInt Signal/Internal PreInt'
//  '<S165>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller/preSat Signal/Forward_Path'
//  '<S166>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Anti-windup'
//  '<S167>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/D Gain'
//  '<S168>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/External Derivative'
//  '<S169>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Filter'
//  '<S170>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Filter ICs'
//  '<S171>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/I Gain'
//  '<S172>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Ideal P Gain'
//  '<S173>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Ideal P Gain Fdbk'
//  '<S174>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Integrator'
//  '<S175>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Integrator ICs'
//  '<S176>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/N Copy'
//  '<S177>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/N Gain'
//  '<S178>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/P Copy'
//  '<S179>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Parallel P Gain'
//  '<S180>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Reset Signal'
//  '<S181>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Saturation'
//  '<S182>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Saturation Fdbk'
//  '<S183>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Sum'
//  '<S184>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Sum Fdbk'
//  '<S185>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Tracking Mode'
//  '<S186>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Tracking Mode Sum'
//  '<S187>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Tsamp - Integral'
//  '<S188>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Tsamp - Ngain'
//  '<S189>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/postSat Signal'
//  '<S190>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/preInt Signal'
//  '<S191>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/preSat Signal'
//  '<S192>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Anti-windup/Passthrough'
//  '<S193>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/D Gain/Disabled'
//  '<S194>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/External Derivative/Disabled'
//  '<S195>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Filter/Disabled'
//  '<S196>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Filter ICs/Disabled'
//  '<S197>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/I Gain/Internal Parameters'
//  '<S198>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Ideal P Gain/Passthrough'
//  '<S199>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Ideal P Gain Fdbk/Disabled'
//  '<S200>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Integrator/Discrete'
//  '<S201>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Integrator ICs/Internal IC'
//  '<S202>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/N Copy/Disabled wSignal Specification'
//  '<S203>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/N Gain/Disabled'
//  '<S204>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/P Copy/Disabled'
//  '<S205>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Parallel P Gain/Internal Parameters'
//  '<S206>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Reset Signal/Disabled'
//  '<S207>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Saturation/Passthrough'
//  '<S208>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Saturation Fdbk/Disabled'
//  '<S209>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Sum/Sum_PI'
//  '<S210>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Sum Fdbk/Disabled'
//  '<S211>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Tracking Mode/Disabled'
//  '<S212>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Tracking Mode Sum/Passthrough'
//  '<S213>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Tsamp - Integral/TsSignalSpecification'
//  '<S214>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/Tsamp - Ngain/Passthrough'
//  '<S215>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/postSat Signal/Forward_Path'
//  '<S216>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/preInt Signal/Internal PreInt'
//  '<S217>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller1/preSat Signal/Forward_Path'
//  '<S218>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Anti-windup'
//  '<S219>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/D Gain'
//  '<S220>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/External Derivative'
//  '<S221>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Filter'
//  '<S222>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Filter ICs'
//  '<S223>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/I Gain'
//  '<S224>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Ideal P Gain'
//  '<S225>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Ideal P Gain Fdbk'
//  '<S226>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Integrator'
//  '<S227>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Integrator ICs'
//  '<S228>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/N Copy'
//  '<S229>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/N Gain'
//  '<S230>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/P Copy'
//  '<S231>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Parallel P Gain'
//  '<S232>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Reset Signal'
//  '<S233>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Saturation'
//  '<S234>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Saturation Fdbk'
//  '<S235>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Sum'
//  '<S236>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Sum Fdbk'
//  '<S237>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Tracking Mode'
//  '<S238>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Tracking Mode Sum'
//  '<S239>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Tsamp - Integral'
//  '<S240>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Tsamp - Ngain'
//  '<S241>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/postSat Signal'
//  '<S242>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/preInt Signal'
//  '<S243>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/preSat Signal'
//  '<S244>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Anti-windup/Passthrough'
//  '<S245>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/D Gain/Disabled'
//  '<S246>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/External Derivative/Disabled'
//  '<S247>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Filter/Disabled'
//  '<S248>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Filter ICs/Disabled'
//  '<S249>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/I Gain/Internal Parameters'
//  '<S250>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Ideal P Gain/Passthrough'
//  '<S251>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Ideal P Gain Fdbk/Disabled'
//  '<S252>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Integrator/Discrete'
//  '<S253>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Integrator ICs/Internal IC'
//  '<S254>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/N Copy/Disabled wSignal Specification'
//  '<S255>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/N Gain/Disabled'
//  '<S256>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/P Copy/Disabled'
//  '<S257>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Parallel P Gain/Internal Parameters'
//  '<S258>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Reset Signal/Disabled'
//  '<S259>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Saturation/Passthrough'
//  '<S260>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Saturation Fdbk/Disabled'
//  '<S261>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Sum/Sum_PI'
//  '<S262>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Sum Fdbk/Disabled'
//  '<S263>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Tracking Mode/Disabled'
//  '<S264>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Tracking Mode Sum/Passthrough'
//  '<S265>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Tsamp - Integral/TsSignalSpecification'
//  '<S266>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/Tsamp - Ngain/Passthrough'
//  '<S267>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/postSat Signal/Forward_Path'
//  '<S268>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/preInt Signal/Internal PreInt'
//  '<S269>' : 'Simu_Model_260511_windanalysis/HPA_Control_System/Mode2_Cruise/Longitudinal_Cruise/PID Controller2/preSat Signal/Forward_Path'

#endif                                 // Mode2_Cruise_h_

//
// File trailer for generated code.
//
// [EOF]
//
