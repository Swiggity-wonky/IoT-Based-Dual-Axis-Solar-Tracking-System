#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <string>

class MotorController {
public:
    MotorController(int servoPin, int stepperPin1, int stepperPin2, int stepperPin3, int stepperPin4);
    
    void moveServo(int angle);

    void rotateStepper(int steps, bool clockwise);

    void resetStepper();
private:
    int servoPin;
    int stepperPins[4];
    const int stepSequence[4][4] = {
        {1, 0, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 1, 1}
    };
};

#endif 
