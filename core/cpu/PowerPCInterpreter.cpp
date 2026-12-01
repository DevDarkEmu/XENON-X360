#include "PowerPCInterpreter.h"

namespace Xenon {

CpuStepResult PowerPCInterpreter::execute(
    CpuState& cpu,
    uint32_t instruction
) const {

    const uint32_t opcode = instruction >> 26;
    const uint32_t rt = (instruction >> 21) & 0x1F;
    const uint32_t ra = (instruction >> 16) & 0x1F;
    const uint32_t immediate = instruction & 0xFFFF;

    switch (opcode) {

        // ADDI
        case 14: {
            const int64_t value =
                static_cast<int16_t>(immediate);

            const uint64_t base =
                (ra == 0) ? 0 : cpu.gpr[ra];

            cpu.gpr[rt] = base + value;
            break;
        }

        // ORI
        case 24: {
            cpu.gpr[ra] =
                cpu.gpr[rt] | immediate;
            break;
        }

        default:
            return CpuStepResult::UnsupportedInstruction;
    }

    cpu.pc += 4;

    return CpuStepResult::Executed;
}

}
