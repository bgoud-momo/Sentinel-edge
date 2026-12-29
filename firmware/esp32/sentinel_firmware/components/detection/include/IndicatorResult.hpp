#pragma once
#include "MachineState.hpp"

struct IndicatorResult
{
    float deviation{0.0f};
    MachineState state{MachineState::NORMAL};
};
