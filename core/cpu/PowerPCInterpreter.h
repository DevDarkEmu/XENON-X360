#pragma once

#include <cstdint>
#include "CpuState.h"

namespace Xenon {

enum class CpuStepResult {
    Executed,
    UnsupportedInstruction
};

class PowerPCInterpreter {
public:
    CpuStepResult execute(
        CpuState& cpu,
        uint32_t instruction
    ) const;
};

}
