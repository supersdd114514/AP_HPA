/*
  AP_HPA_Cruise - wrapper implementation
 */

#include "AP_HPA_Cruise.h"

AP_HPA_Cruise::AP_HPA_Cruise() :
    _enabled(false)
{
    _input.Enable = 0;
    _input.Ts = 0.01; // default 100Hz
}

void AP_HPA_Cruise::enable()
{
    _input.Enable = 1;
    _enabled = true;
}

void AP_HPA_Cruise::disable()
{
    _input.Enable = 0;
    _enabled = false;
}

void AP_HPA_Cruise::set_gyro(const Vector3f &gyro)
{
    // gyro is in rad/s, store in pqr_WithWind (body rates)
    _input.pqr_WithWind[0] = gyro.x;
    _input.pqr_WithWind[1] = gyro.y;
    _input.pqr_WithWind[2] = gyro.z;
}

void AP_HPA_Cruise::update()
{
    // push inputs to controller
    //压入输入
    _controller.setExternalInputs(&_input);

    // execute one control step
    //执行单步处理
    _controller.step();

    // read outputs
    //输出
    _output = _controller.getExternalOutputs();
}
