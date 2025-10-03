#include "INA169.h"
#include <fstream>
#include <iostream>

INA169::INA169(const std::string& adcFilePath, float vRef, float rLoad, float rShunt, int adcMaxValue)
    : adcFilePath(adcFilePath), vRef(vRef), rLoad(rLoad), rShunt(rShunt), adcMaxValue(adcMaxValue) {}

int INA169::readADC() const {
    std::ifstream adcFile(adcFilePath);
    if (!adcFile.is_open()) {
        std::cerr << "Error: Unable to read ADC file at " << adcFilePath << std::endl;
        return -1;
    }

    int adcValue;
    adcFile >> adcValue;
    adcFile.close();
    return adcValue;
}

float INA169::calculatePanelVoltage(int adcValue) const {
    if (adcValue < 0) return -1.0;  // Invalid ADC reading

    float vOut = (adcValue / static_cast<float>(adcMaxValue)) * vRef; // Convert ADC value to voltage
    float vPanel = vOut * (rLoad + rShunt) / rShunt;                 // Calculate solar panel voltage
    return vPanel;
}
