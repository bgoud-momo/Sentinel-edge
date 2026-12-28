#pragma once
#include <cstdint>

struct SensorSample {   
    std::uint64_t timestamp;
    float ax;
    float ay;
    float az;
    float temperature;
    float current;
}; 