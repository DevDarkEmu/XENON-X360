#pragma once

#include <cstdint>

#include "CpuState.h"
#include "Memory.h"

namespace Xenon {

enum class CpuStepResult {
    Executed,
    UnsupportedInstruction,
    MemoryAccessError
};

class PowerPCInterpreter {
public:
    CpuStepResult execute(
        CpuState& cpu,
        uint32_t instruction
    ) const;

    CpuStepResult execute(
        CpuState& cpu,
        Memory& memory,
        uint32_t instruction
    ) const;
};

}
