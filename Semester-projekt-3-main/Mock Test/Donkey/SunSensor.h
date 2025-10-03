#ifndef SUN_SENSOR_H
#define SUN_SENSOR_H

#include <string>

class Light {
public:
    void parseSensorData(const std::string& line);
    std::string determineSunDirection();
private:
    int intensityLeft = 0;
    int intensityRight = 0;
    int intensityUp = 0;
    int intensityDown = 0;
};

#endif // SUN_SENSOR_H
