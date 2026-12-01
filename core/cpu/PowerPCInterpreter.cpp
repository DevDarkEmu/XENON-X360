#include "PowerPCInterpreter.h"

namespace Xenon {

CpuStepResult PowerPCInterpreter::execute(
    CpuState& cpu,
    uint32_t instruction
) const {
    const uint32_t opcode = instruction >> 26;

    const uint32_t rt = (instruction >> 21) & 0x1F;
    const uint32_t ra = (instruction >> 16) & 0x1F;

    const int32_t immediate =
        static_cast<int16_t>(instruction & 0xFFFF);

    switch (opcode) {
        case 14: {
            // ADDI
            const uint32_t base =
                (ra == 0) ? 0 :
                static_cast<uint32_t>(cpu.gpr[ra]);

            cpu.gpr[rt] =
                static_cast<uint32_t>(base + immediate);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case 24: {
            // ORI
            const uint32_t source =
                (instruction >> 21) & 0x1F;

            const uint32_t destination =
                (instruction >> 16) & 0x1F;

            const uint32_t value =
                instruction & 0xFFFF;

            cpu.gpr[destination] =
                static_cast<uint32_t>(cpu.gpr[source]) | value;

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        default:
            return CpuStepResult::UnsupportedInstruction;
    }
}

CpuStepResult PowerPCInterpreter::execute(
    CpuState& cpu,
    Memory& memory,
    uint32_t instruction
) const {
    const uint32_t opcode = instruction >> 26;

    const uint32_t rt = (instruction >> 21) & 0x1F;
    const uint32_t ra = (instruction >> 16) & 0x1F;

    const int32_t displacement =
        static_cast<int16_t>(instruction & 0xFFFF);

    const uint32_t base =
        (ra == 0) ? 0 :
        static_cast<uint32_t>(cpu.gpr[ra]);

    const uint32_t address =
        base + static_cast<uint32_t>(displacement);

    uint32_t value = 0;

    switch (opcode) {
        case 32: {
            // LWZ: Load Word and Zero
            if (!memory.read32(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 36: {
            // STW: Store Word
            value = static_cast<uint32_t>(cpu.gpr[rt]);

            if (!memory.write32(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        default:
            return execute(cpu, instruction);
    }
}

}
