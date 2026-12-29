#pragma once
#include "IndicatorResult.hpp"
#include "MachineState.hpp"

struct DetectionResult
{
    IndicatorResult vibration;
    IndicatorResult temperature;
    IndicatorResult current;
    MachineState globalState{MachineState::NORMAL};
};
