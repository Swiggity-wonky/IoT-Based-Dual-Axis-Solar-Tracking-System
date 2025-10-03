#include "PIDController.h"

PIDController::PIDController(float kp, float ki, float kd)
    : kp(kp), ki(ki), kd(kd), integral(0), previousError(0) {}

float PIDController::compute(float setpoint, float measuredValue) {
    float error = setpoint - measuredValue;
    integral += error;
    float derivative = error - previousError;
    previousError = error;

    return (kp * error) + (ki * integral) + (kd * derivative);
}

void PIDController::reset() {
    integral = 0;
    previousError = 0;
}
