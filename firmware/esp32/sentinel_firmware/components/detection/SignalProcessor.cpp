#include "SignalProcessor.hpp"
#include <cmath>

// Moyenne d'un tableau de float
float SignalProcessor::calculateMean(const float* value, std::size_t size)
{
    if (value == nullptr || size == 0)
    {
        return 0.0f;
    }

    float sum{};

    for (std::size_t i = 0; i < size; i++)
    {
        sum += value[i];
    }

    return sum / size;
}

// RMS d'un tableau de float
float SignalProcessor::calculateRMS(
    const float* value, std::size_t size)
{
    if (value == nullptr || size == 0)
    {
        return 0.0f;
    }

    float sum{};

    for (std::size_t i = 0; i < size; i++)
    {
        sum += value[i] * value[i];
    }

    return std::sqrt(sum / size);
}

// Variance d'un tableau de float
float SignalProcessor::calculateVariance(const float* value, std::size_t size)
{
    if (value == nullptr || size == 0)
    {
        return 0.0f;
    }

    float mean = calculateMean(value, size);
    float sum{};

    for (std::size_t i = 0; i < size; i++)
    {
        float deviation = value[i] - mean;
        sum += deviation * deviation;
    }

    return sum / size;
}

// Moyenne générique d'un attribut
template<typename T>
float SignalProcessor::calculateMean(const T* samples, std::size_t size, float T::*member)
{
    if (samples == nullptr || size == 0 || member == nullptr)
    {
        return 0.0f;
    }

    float sum{};

    for (std::size_t i = 0; i < size; i++)
    {
        sum += samples[i].*member;
    }

    return sum / size;
}

// Variance générique d'un attribut
template<typename T>
float SignalProcessor::calculateVariance(const T* samples, std::size_t size, float T::*member)
{
    if (samples == nullptr || size == 0 || member == nullptr)
    {
        return 0.0f;
    }

    float mean = calculateMean(samples, size, member);
    float sum{};

    for (std::size_t i = 0; i < size; i++)
    {
        float deviation = samples[i].*member - mean;
        sum += deviation * deviation;
    }

    return sum / size;
}

// Traitement global des mesures
SignalFeatures SignalProcessor::process(const SensorSample* samples, std::size_t size)
{
    SignalFeatures features{};

    if (samples == nullptr || size == 0)
    {
        return features;
    }

    float varX = calculateVariance(samples, size, &SensorSample::ax);
    float varY = calculateVariance(samples, size, &SensorSample::ay);
    float varZ = calculateVariance(samples, size, &SensorSample::az);

    features.vibrationRMS = std::sqrt(varX + varY + varZ);
    features.meanTemperature = calculateMean(samples, size, &SensorSample::temperature);
    features.meanCurrent = calculateMean(samples, size, &SensorSample::current);

    return features;
}