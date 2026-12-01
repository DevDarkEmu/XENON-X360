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

    const auto updateCr0 =
        [&cpu](uint32_t result) {
            uint32_t condition = 0;

            if ((result & 0x80000000u) != 0) {
                condition = 0x8;
            }
            else if (result == 0) {
                condition = 0x2;
            }
            else {
                condition = 0x4;
            }

            const uint32_t so = (cpu.xer >> 31) & 1u;
            condition |= so;

            cpu.cr =
                (cpu.cr & 0x0FFFFFFFu) |
                (condition << 28);
        };

    const auto branchCondition =
        [&cpu, instruction](bool decrementCtr) -> bool {

            const uint32_t bo =
                (instruction >> 21) & 0x1F;

            const uint32_t bi =
                (instruction >> 16) & 0x1F;

            bool ctrOk = true;
            bool conditionOk = true;

            const bool ignoreCtr = (bo & 0x04) != 0;
            const bool ignoreCr = (bo & 0x10) != 0;

            if (!ignoreCtr) {
                if (decrementCtr) {
                    cpu.ctr -= 1;
                }

                const bool ctrNonZero = cpu.ctr != 0;
                const bool expectCtrZero = (bo & 0x02) != 0;

                ctrOk = ctrNonZero != expectCtrZero;
            }

            if (!ignoreCr) {
                const uint32_t crMask = 1u << (31u - bi);
                const bool crBit = (cpu.cr & crMask) != 0;
                const bool expectCr = (bo & 0x08) != 0;

                conditionOk = crBit == expectCr;
            }

            return ctrOk && conditionOk;
        };

    switch (opcode) {

        case 14: {
            const uint32_t base =
                (ra == 0) ? 0 :
                static_cast<uint32_t>(cpu.gpr[ra]);

            cpu.gpr[rt] =
                base + static_cast<uint32_t>(immediate);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case 24: {
            const uint32_t source = rt;
            const uint32_t destination = ra;
            const uint32_t value = instruction & 0xFFFF;

            cpu.gpr[destination] =
                static_cast<uint32_t>(cpu.gpr[source]) | value;

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case 18: {
            uint32_t displacement =
                instruction & 0x03FFFFFC;

            if (displacement & 0x02000000) {
                displacement |= 0xFC000000;
            }

            const int32_t offset =
                static_cast<int32_t>(displacement);

            const bool absolute = (instruction & 0x02) != 0;
            const bool link = (instruction & 0x01) != 0;

            const uint32_t oldPc = cpu.pc;

            const uint32_t target = absolute
                ? static_cast<uint32_t>(offset)
                : oldPc + static_cast<uint32_t>(offset);

            if (link) {
                cpu.lr = oldPc + 4;
            }

            cpu.pc = target;
            return CpuStepResult::Executed;
        }

        case 16: {
            uint32_t displacement =
                instruction & 0x0000FFFC;

            if (displacement & 0x00008000) {
                displacement |= 0xFFFF0000;
            }

            const int32_t offset =
                static_cast<int32_t>(displacement);

            const bool absolute = (instruction & 0x02) != 0;
            const bool link = (instruction & 0x01) != 0;

            const uint32_t oldPc = cpu.pc;

            if (branchCondition(true)) {
                const uint32_t target = absolute
                    ? static_cast<uint32_t>(offset)
                    : oldPc + static_cast<uint32_t>(offset);

                if (link) {
                    cpu.lr = oldPc + 4;
                }

                cpu.pc = target;
            }
            else {
                cpu.pc = oldPc + 4;
            }

            return CpuStepResult::Executed;
        }

        case 19: {
            const uint32_t xo =
                (instruction >> 1) & 0x3FF;

            const bool link = (instruction & 0x01) != 0;
            const uint32_t oldPc = cpu.pc;

            if (xo == 16) {
                const uint32_t target =
                    static_cast<uint32_t>(cpu.lr) & ~0x03u;

                if (branchCondition(true)) {
                    if (link) {
                        cpu.lr = oldPc + 4;
                    }

                    cpu.pc = target;
                }
                else {
                    cpu.pc = oldPc + 4;
                }

                return CpuStepResult::Executed;
            }

            if (xo == 528) {
                const uint32_t bo =
                    (instruction >> 21) & 0x1F;

                if ((bo & 0x04) == 0) {
                    return CpuStepResult::UnsupportedInstruction;
                }

                const uint32_t target =
                    static_cast<uint32_t>(cpu.ctr) & ~0x03u;

                if (branchCondition(false)) {
                    if (link) {
                        cpu.lr = oldPc + 4;
                    }

                    cpu.pc = target;
                }
                else {
                    cpu.pc = oldPc + 4;
                }

                return CpuStepResult::Executed;
            }

            return CpuStepResult::UnsupportedInstruction;
        }

        case 31: {
            const uint32_t rb =
                (instruction >> 11) & 0x1F;

            const uint32_t xo =
                (instruction >> 1) & 0x3FF;

            const bool record = (instruction & 0x01) != 0;

            const uint32_t a =
                static_cast<uint32_t>(cpu.gpr[ra]);

            const uint32_t b =
                static_cast<uint32_t>(cpu.gpr[rb]);

            switch (xo) {

                case 0: {
                    const uint32_t bf =
                        (instruction >> 23) & 0x07;

                    const uint32_t length =
                        (instruction >> 21) & 0x01;

                    if (length != 0) {
                        return CpuStepResult::UnsupportedInstruction;
                    }

                    const int32_t left = static_cast<int32_t>(a);
                    const int32_t right = static_cast<int32_t>(b);

                    uint32_t result = 0;

                    if (left < right) {
                        result = 0x8;
                    }
                    else if (left > right) {
                        result = 0x4;
                    }
                    else {
                        result = 0x2;
                    }

                    const uint32_t shift = 28 - (bf * 4);
                    const uint32_t mask = 0xF << shift;
                    const uint32_t so = (cpu.xer >> 31) & 1;

                    result |= so;

                    cpu.cr =
                        (cpu.cr & ~mask) |
                        (result << shift);

                    break;
                }

                case 24: {
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    const uint32_t shift = b & 0x3F;

                    const uint32_t result =
                        (shift & 0x20) ? 0 : (source << shift);

                    cpu.gpr[ra] = result;

                    if (record) updateCr0(result);
                    break;
                }

                case 28: {
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    const uint32_t result = source & b;

                    cpu.gpr[ra] = result;

                    if (record) updateCr0(result);
                    break;
                }

                case 316: {
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    const uint32_t result = source ^ b;

                    cpu.gpr[ra] = result;

                    if (record) updateCr0(result);
                    break;
                }

                case 444: {
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    const uint32_t result = source | b;

                    cpu.gpr[ra] = result;

                    if (record) updateCr0(result);
                    break;
                }

                case 266: {
                    const uint32_t result = a + b;

                    cpu.gpr[rt] = result;

                    if (record) updateCr0(result);
                    break;
                }

                case 40: {
                    const uint32_t result = b - a;

                    cpu.gpr[rt] = result;

                    if (record) updateCr0(result);
                    break;
                }

                case 235: {
                    const uint32_t result = a * b;

                    cpu.gpr[rt] = result;

                    if (record) updateCr0(result);
                    break;
                }

                case 536: {
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    const uint32_t shift = b & 0x3F;

                    const uint32_t result =
                        (shift & 0x20) ? 0 : (source >> shift);

                    cpu.gpr[ra] = result;

                    if (record) updateCr0(result);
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

// Execução de instruções que utilizam memória.
CpuStepResult PowerPCInterpreter::execute(
    CpuState& cpu,
    Memory& memory,
    uint32_t instruction
) const {

    const uint32_t opcode = instruction >> 26;

    const uint32_t rt =
        (instruction >> 21) & 0x1F;

    const uint32_t ra =
        (instruction >> 16) & 0x1F;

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
            // LWZ.
            if (!memory.read32(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 34: {
            // LBZ.
            uint8_t byteValue = 0;

            if (!memory.read8(address, byteValue)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = byteValue;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 35: {
            // LBZU: carrega byte e atualiza RA.
            if (ra == 0 || ra == rt) {
                return CpuStepResult::UnsupportedInstruction;
            }

            uint8_t byteValue = 0;

            if (!memory.read8(address, byteValue)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = byteValue;
            cpu.gpr[ra] = address;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 40: {
            // LHZ.
            uint16_t halfValue = 0;

            if (!memory.read16(address, halfValue)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = halfValue;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 41: {
            // LHZU: carrega meia palavra e atualiza RA.
            if (ra == 0 || ra == rt) {
                return CpuStepResult::UnsupportedInstruction;
            }

            uint16_t halfValue = 0;

            if (!memory.read16(address, halfValue)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = halfValue;
            cpu.gpr[ra] = address;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 36: {
            // STW.
            value = static_cast<uint32_t>(cpu.gpr[rt]);

            if (!memory.write32(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 38: {
            // STB.
            const uint8_t byteValue =
                static_cast<uint8_t>(cpu.gpr[rt]);

            if (!memory.write8(address, byteValue)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 39: {
            // STBU: armazena byte e atualiza RA.
            if (ra == 0) {
                return CpuStepResult::UnsupportedInstruction;
            }

            const uint8_t byteValue =
                static_cast<uint8_t>(cpu.gpr[rt]);

            if (!memory.write8(address, byteValue)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[ra] = address;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 44: {
            // STH.
            const uint16_t halfValue =
                static_cast<uint16_t>(cpu.gpr[rt]);

            if (!memory.write16(address, halfValue)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 45: {
            // STHU: armazena meia palavra e atualiza RA.
            if (ra == 0) {
                return CpuStepResult::UnsupportedInstruction;
            }

            const uint16_t halfValue =
                static_cast<uint16_t>(cpu.gpr[rt]);

            if (!memory.write16(address, halfValue)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[ra] = address;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        default:
            return execute(cpu, instruction);
    }
}

}
