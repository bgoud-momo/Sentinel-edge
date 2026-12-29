#include "AnomalyDetector.hpp"
#include "MachineState.hpp"
#include <cmath>
#include <algorithm>
#include <limits>

AnomalyDetector::AnomalyDetector(float warningThreshold,
                                 float criticalThreshold)
    : warningThreshold{warningThreshold},
      criticalThreshold{criticalThreshold},
      result{}
{
    if (!std::isfinite(warningThreshold) ||
        !std::isfinite(criticalThreshold) ||
        warningThreshold <= 0.0f ||
        criticalThreshold <= warningThreshold)
    {
        this->warningThreshold = 0.20f;
        this->criticalThreshold = 0.50f;
    }
}

float AnomalyDetector::calculateDeviation(float value,
                                          float baseline)
{
    constexpr float epsilon = 1e-6f;

    if (std::abs(baseline) < epsilon)
    {
        if (std::abs(value - baseline) < epsilon)
        {
            return 0.0f;
        }

        return std::numeric_limits<float>::infinity();
    }

    return std::abs(value - baseline) / std::abs(baseline);
}

MachineState AnomalyDetector::classify(float deviation) const
{
    if (deviation >= criticalThreshold)
        return MachineState::CRITIQUE;

    if (deviation >= warningThreshold)
        return MachineState::ANORMAL;

    return MachineState::NORMAL;
}

IndicatorResult AnomalyDetector::evaluateIndicator(float value, float baseline) const
{
    IndicatorResult indicator{};
    indicator.deviation = calculateDeviation(value, baseline);
    indicator.state = classify(indicator.deviation);
    return indicator;
}

DetectionResult AnomalyDetector::detect(const SignalFeatures &features,
                                        const SignalFeatures &baseline)
{
    result.vibration = evaluateIndicator(features.vibrationRMS, baseline.vibrationRMS);
    result.temperature = evaluateIndicator(features.meanTemperature, baseline.meanTemperature);
    result.current = evaluateIndicator(features.meanCurrent, baseline.meanCurrent);

    result.globalState = std::max({result.vibration.state,
                                   result.temperature.state,
                                   result.current.state});

    return result;
}

MachineState AnomalyDetector::getState() const
{
    return result.globalState;
}

DetectionResult AnomalyDetector::getResult() const
{
    return result;
}