#include "Calibration.hpp"

Calibration::Calibration(std::size_t requiredSamples)
    : baseline{},
      accumulatedFeatures{},
      sampleCount{0},
      requiredSamples{requiredSamples == 0 ? 1 : requiredSamples},
      calibrated{false}
{
}

void Calibration::calibrate(const SignalFeatures &features)
{
    if (calibrated)
    {
        return;
    }

    accumulatedFeatures.vibrationRMS += features.vibrationRMS;
    accumulatedFeatures.meanTemperature += features.meanTemperature;
    accumulatedFeatures.meanCurrent += features.meanCurrent;

    ++sampleCount;

    if (sampleCount >= requiredSamples)
    {
        const float count = static_cast<float>(sampleCount);

        baseline.vibrationRMS = accumulatedFeatures.vibrationRMS / count;
        baseline.meanTemperature = accumulatedFeatures.meanTemperature / count;
        baseline.meanCurrent = accumulatedFeatures.meanCurrent / count;

        calibrated = true;
    }
}

SignalFeatures Calibration::getBaseline() const
{
    return baseline;
}

bool Calibration::isCalibrated() const
{
    return calibrated;
}

void Calibration::reset()
{
    baseline = {};
    accumulatedFeatures = {};
    sampleCount = 0;
    calibrated = false;
}