#pragma once

#include "SignalFeatures.hpp"
#include "SensorSample.hpp"
#include <cstddef>

class SignalProcessor
{
public:
    static float calculateMean(const float *value, std::size_t size);
    static float calculateRMS(const float *value, std::size_t size);
    static float calculateVariance(const float *value, std::size_t size);
    template <typename T>
    static float calculateMean(const T *samples, std::size_t size, float T::*member);
    template <typename T>
    static float calculateVariance(const T *samples, std::size_t size, float T::*member);
    static SignalFeatures process(const SensorSample *samples, std::size_t size);
};