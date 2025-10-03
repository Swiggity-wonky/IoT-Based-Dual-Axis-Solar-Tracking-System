#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

class PIDController {
public:
    PIDController(float kp, float ki, float kd);

    float compute(float setpoint, float measuredValue);

    void reset();

private:
    float kp; 
    float ki; 
    float kd; 

    float integral;       
    float previousError;  
};

#endif // PID_CONTROLLER_H
