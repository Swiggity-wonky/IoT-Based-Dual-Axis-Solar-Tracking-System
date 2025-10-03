#include <iostream>
#include <fstream>
#include <wiringPi.h>
#include "Light.h"
#include "MotorController.h"

#define SERVO_PIN 1
#define STEPPER_PIN1 4
#define STEPPER_PIN2 5
#define STEPPER_PIN3 6
#define STEPPER_PIN4 7

int main() {
    
    wiringPiSetup();

    // Create a MotorController object
    MotorController motorController(SERVO_PIN, STEPPER_PIN1, STEPPER_PIN2, STEPPER_PIN3, STEPPER_PIN4);

    // Create a Light object to handle sensor data
    Light lightSensor;

    // Open the serial port to read data from ESP32
    std::ifstream serialInput("/dev/ttyS0");
    if (!serialInput.is_open()) {
        std::cerr << "Error: Cannot open serial port" << std::endl;
        return 1;
    }

    std::string line;
    while (true) {
        if (std::getline(serialInput, line)) {
            // Parse sensor data
            lightSensor.parseSensorData(line);

            // Determine the direction of the sun
            std::string direction = lightSensor.determineSunDirection();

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
        }

        // Delay to avoid overloading the system
        delay(100);
    }

    return 0;
}
