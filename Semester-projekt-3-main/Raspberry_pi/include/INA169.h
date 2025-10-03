#ifndef INA169_H
#define INA169_H

#include <string>

class INA169 {
public:
    INA169(const std::string& adcFilePath, float vRef, float rLoad, float rShunt, int adcMaxValue);

    // Read ADC value from the ASE HAT
    int readADC() const;

    // Calculate the solar panel voltage
    float calculatePanelVoltage(int adcValue) const;

private:
    std::string adcFilePath;  // Path to the ADC file
    float vRef;               // Reference voltage for ADC
    float rLoad;              // Load resistor value in ohms
    float rShunt;             // Shunt resistor value in ohms
    int adcMaxValue;          // Maximum ADC resolution value
};

#endif // INA169_H
