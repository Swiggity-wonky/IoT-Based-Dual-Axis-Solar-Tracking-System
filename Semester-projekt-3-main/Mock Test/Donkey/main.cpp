#include <iostream>
#include <wiringPi.h>
#include "SunSensor.h"
#include "MotorController.h"

#define SERVO_PIN 1
#define STEPPER_PIN1 4
#define STEPPER_PIN2 5
#define STEPPER_PIN3 6
#define STEPPER_PIN4 7

int main() {
    wiringPiSetup();

    MotorController motorController(SERVO_PIN, STEPPER_PIN1, STEPPER_PIN2, STEPPER_PIN3, STEPPER_PIN4);
    SunSensor Light;

    // Simulated sensor data
    struct DummyData {
        int left, right, up, down;
    };

    DummyData testData[] = {
        {100, 50, 30, 20},   // Strongest intensity on the left
        {20, 120, 30, 50},   // Strongest intensity on the right
        {20, 30, 150, 40},   // Strongest intensity up
        {10, 15, 20, 180},   // Strongest intensity down
        {0, 0, 0, 0},        // No light detected (Unknown)
    };

    for (const auto& data : testData) {
        // Simulate light data
        Light.intensityLeft = data.left;
        Light.intensityRight = data.right;
        Light.intensityUp = data.up;
        Light.intensityDown = data.down;

        std::string direction = Light.determineSunDirection();

        if (direction == "Venstre") {
            std::cout << "Sun direction: Left" << std::endl;
            motorController.rotateStepper(50, false); 
        } 
        else if (direction == "Højre") {
            std::cout << "Sun direction: Right" << std::endl;
            motorController.rotateStepper(50, true); 
        } 
        else if (direction == "Op") {
            std::cout << "Sun direction: Up" << std::endl;
            motorController.moveServo(90); 
        } 
        else if (direction == "Ned") {
            std::cout << "Sun direction: Down" << std::endl;
            motorController.moveServo(0); 
        } 
        else {
            std::cout << "Sun direction: Unknown" << std::endl;
        }

        delay(1000); // Pause between tests
    }

    return 0;
}
