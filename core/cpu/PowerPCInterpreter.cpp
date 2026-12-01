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
            // ADDI: RT = RA + SI
            const uint32_t base =
                (ra == 0) ? 0 :
                static_cast<uint32_t>(cpu.gpr[ra]);

            cpu.gpr[rt] =
                base + static_cast<uint32_t>(immediate);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case 24: {
            // ORI: RA = RS | UI
            const uint32_t source = rt;
            const uint32_t destination = ra;
            const uint32_t value = instruction & 0xFFFF;

            cpu.gpr[destination] =
                static_cast<uint32_t>(cpu.gpr[source]) | value;

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case 31: {
            const uint32_t rb =
                (instruction >> 11) & 0x1F;

            const uint32_t xo =
                (instruction >> 1) & 0x3FF;

            const uint32_t a =
                static_cast<uint32_t>(cpu.gpr[ra]);

            const uint32_t b =
                static_cast<uint32_t>(cpu.gpr[rb]);

            switch (xo) {

                case 0: {
                    // CMP: comparação de 32 bits
                    const uint32_t bf =
                        (instruction >> 23) & 0x07;

                    const uint32_t length =
                        (instruction >> 21) & 0x01;

                    if (length != 0) {
                        return CpuStepResult::UnsupportedInstruction;
                    }

                    const int32_t left =
                        static_cast<int32_t>(a);

                    const int32_t right =
                        static_cast<int32_t>(b);

                    uint32_t result = 0;

                    if (left < right) {
                        result = 0x8;
                    } else if (left > right) {
                        result = 0x4;
                    } else {
                        result = 0x2;
                    }

                    const uint32_t shift = 28 - (bf * 4);
                    const uint32_t mask = 0xF << shift;

                    const uint32_t so =
                        (cpu.xer >> 31) & 1;

                    result |= so;

                    cpu.cr =
                        (cpu.cr & ~mask) |
                        (result << shift);

                    break;
                }

                case 24: {
                    // SLW: RA = RS << RB
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    const uint32_t shift = b & 0x3F;

                    cpu.gpr[ra] =
                        (shift & 0x20)
                        ? 0
                        : (source << shift);

                    break;
                }

                case 28: {
                    // AND: RA = RS & RB
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    cpu.gpr[ra] = source & b;

                    break;
                }

                case 316: {
                    // XOR: RA = RS ^ RB
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    cpu.gpr[ra] = source ^ b;

                    break;
                }

                case 444: {
                    // OR: RA = RS | RB
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    cpu.gpr[ra] = source | b;

                    break;
                }

                case 266: {
                    // ADD: RT = RA + RB
                    cpu.gpr[rt] = a + b;

                    break;
                }

                case 40: {
                    // SUBF: RT = RB - RA
                    cpu.gpr[rt] = b - a;

                    break;
                }

                case 235: {
                    // MULLW: multiplicação de 32 bits
                    cpu.gpr[rt] = a * b;

                    break;
                }

                case 536: {
                    // SRW: RA = RS >> RB
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    const uint32_t shift = b & 0x3F;

                    cpu.gpr[ra] =
                        (shift & 0x20)
                        ? 0
                        : (source >> shift);

                    break;
                }

                default:
                    return CpuStepResult::UnsupportedInstruction;
            }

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
            // LWZ: leitura de memória
            if (!memory.read32(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 36: {
            // STW: escrita na memória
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
