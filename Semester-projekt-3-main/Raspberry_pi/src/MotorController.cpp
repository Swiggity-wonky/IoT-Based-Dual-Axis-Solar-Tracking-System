#include "MotorController.h"
#include <wiringPi.h>
#include <softPwm.h>

MotorController::MotorController(int servoPin, int stepperPin1, int stepperPin2, int stepperPin3, int stepperPin4)
    : servoPin(servoPin), stepperPins{stepperPin1, stepperPin2, stepperPin3, stepperPin4} {

    softPwmCreate(servoPin, 0, 200);

    for (int pin : stepperPins) {
        pinMode(pin, OUTPUT);
    }
}

void MotorController::moveServo(int angle) {
    int pwmValue = (angle * 200) / 180; 
    softPwmWrite(servoPin, pwmValue);
}

void MotorController::rotateStepper(int steps, bool clockwise) {
    for (int i = 0; i < steps; i++) {
        int stepIndex = clockwise ? i % 4 : (3 - (i % 4));
        for (int j = 0; j < 4; j++) {
            digitalWrite(stepperPins[j], stepSequence[stepIndex][j]);
        }
        delay(2); 
    }
    resetStepper();
}

void MotorController::resetStepper() {
    for (int pin : stepperPins) {
        digitalWrite(pin, LOW);
    }
}
