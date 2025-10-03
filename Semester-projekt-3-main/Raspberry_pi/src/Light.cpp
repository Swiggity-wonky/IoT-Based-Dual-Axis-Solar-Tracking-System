#include "Light.h"
#include <sstream>
#include <algorithm>
#include <iostream>

// Parse the CSV line and update sensor values
void Light::parseSensorData(const std::string& line) {
    std::istringstream ss(line);
    char comma;

    ss >> intensityLeft >> comma >> intensityRight >> comma >> intensityUp >> comma >> intensityDown;
}

// Determine the direction of maximum intensity
std::string Light::determineSunDirection() {
    int maxIntensity = std::max({intensityLeft, intensityRight, intensityUp, intensityDown});
    if (maxIntensity == intensityLeft) return "Venstre";
    if (maxIntensity == intensityRight) return "Højre";
    if (maxIntensity == intensityUp) return "Op";
    if (maxIntensity == intensityDown) return "Ned";

    return "Ukendt"; // Default case
}
