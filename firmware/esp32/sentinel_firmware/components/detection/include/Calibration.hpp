#pragma once

#include "SignalFeatures.hpp"
#include <cstddef>

class Calibration
{
private:
    SignalFeatures baseline;
    SignalFeatures accumulatedFeatures;
    std::size_t sampleCount;
    std::size_t requiredSamples;
    bool calibrated;

public:
    explicit Calibration(std::size_t requiredSamples);
    void calibrate(const SignalFeatures& features);
    SignalFeatures getBaseline() const;
    bool isCalibrated() const;
    void reset();
};
