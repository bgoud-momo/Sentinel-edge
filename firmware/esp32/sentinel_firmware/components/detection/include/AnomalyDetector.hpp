#pragma once
#include "MachineState.hpp"
#include "SignalFeatures.hpp"
#include "DetectionResult.hpp"
#include "IndicatorResult.hpp"

class AnomalyDetector
{
private:
    float warningThreshold;
    float criticalThreshold;
    DetectionResult result;
    static float calculateDeviation(float value, float baseline);
    MachineState classify(float deviation) const;
    IndicatorResult evaluateIndicator(float value, float baseline) const;

public:
    explicit AnomalyDetector(float warningThreshold,
                             float criticalThreshold);
    DetectionResult detect(const SignalFeatures &features,
                           const SignalFeatures &baseline);
    MachineState getState() const;
    DetectionResult getResult() const;
};
