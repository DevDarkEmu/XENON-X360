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

    // Avalia as condições de desvio PowerPC.
    const auto branchCondition =
        [&cpu, instruction](bool decrementCtr) -> bool {

            const uint32_t bo =
                (instruction >> 21) & 0x1F;

            const uint32_t bi =
                (instruction >> 16) & 0x1F;

            bool ctrOk = true;
            bool conditionOk = true;

            // BO[2]: determina se o CTR deve ser ignorado.
            const bool ignoreCtr =
                (bo & 0x04) != 0;

            // BO[0]: determina se o CR deve ser ignorado.
            const bool ignoreCr =
                (bo & 0x10) != 0;

            // Teste do contador CTR.
            if (!ignoreCtr) {

                if (decrementCtr) {
                    cpu.ctr -= 1;
                }

                const bool ctrNonZero =
                    cpu.ctr != 0;

                // BO[3]: determina a condição esperada do CTR.
                const bool expectCtrZero =
                    (bo & 0x02) != 0;

                ctrOk =
                    ctrNonZero != expectCtrZero;
            }

            // Teste do registrador CR.
            if (!ignoreCr) {

                // Cada campo do CR possui quatro bits.
                // BI seleciona um bit específico.
                const uint32_t crMask =
                    1u << (31u - bi);

                const bool crBit =
                    (cpu.cr & crMask) != 0;

                // BO[1]: valor esperado do bit CR.
                const bool expectCr =
                    (bo & 0x08) != 0;

                conditionOk =
                    crBit == expectCr;
            }

            return ctrOk && conditionOk;
        };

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

        // B: desvio incondicional.
        case 18: {
            uint32_t displacement =
                instruction & 0x03FFFFFC;

            if (displacement & 0x02000000) {
                displacement |= 0xFC000000;
            }

            const int32_t offset =
                static_cast<int32_t>(displacement);

            const bool absolute =
                (instruction & 0x02) != 0;

            const bool link =
                (instruction & 0x01) != 0;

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

        // BC: desvio condicional.
        case 16: {
            uint32_t displacement =
                instruction & 0x0000FFFC;

            if (displacement & 0x00008000) {
                displacement |= 0xFFFF0000;
            }

            const int32_t offset =
                static_cast<int32_t>(displacement);

            const bool absolute =
                (instruction & 0x02) != 0;

            const bool link =
                (instruction & 0x01) != 0;

            const uint32_t oldPc = cpu.pc;

            if (branchCondition(true)) {

                const uint32_t target = absolute
                    ? static_cast<uint32_t>(offset)
                    : oldPc + static_cast<uint32_t>(offset);

                if (link) {
                    cpu.lr = oldPc + 4;
                }

                cpu.pc = target;

            } else {
                cpu.pc = oldPc + 4;
            }

            return CpuStepResult::Executed;
        }

        // Desvios especiais.
        case 19: {
            const uint32_t xo =
                (instruction >> 1) & 0x3FF;

            const bool link =
                (instruction & 0x01) != 0;

            const uint32_t oldPc = cpu.pc;

            // BCLR: desvio utilizando LR.
            if (xo == 16) {

                // Captura o destino antes de atualizar LR.
                const uint32_t target =
                    static_cast<uint32_t>(cpu.lr) & ~0x03u;

                if (branchCondition(true)) {

                    if (link) {
                        cpu.lr = oldPc + 4;
                    }

                    cpu.pc = target;

                } else {
                    cpu.pc = oldPc + 4;
                }

                return CpuStepResult::Executed;
            }

            // BCCTR: desvio utilizando CTR.
            if (xo == 528) {

                const uint32_t bo =
                    (instruction >> 21) & 0x1F;

                // BCCTR não pode decrementar CTR.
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

                } else {
                    cpu.pc = oldPc + 4;
                }

                return CpuStepResult::Executed;
            }

            return CpuStepResult::UnsupportedInstruction;
        }

        // Instruções do grupo X-form.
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
                    // CMP: comparação de 32 bits.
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

                    const uint32_t shift =
                        28 - (bf * 4);

                    const uint32_t mask =
                        0xF << shift;

                    const uint32_t so =
                        (cpu.xer >> 31) & 1;

                    result |= so;

                    cpu.cr =
                        (cpu.cr & ~mask) |
                        (result << shift);

                    break;
                }

                case 24: {
                    // SLW: RA = RS << RB.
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
                    // AND: RA = RS & RB.
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    cpu.gpr[ra] = source & b;

                    break;
                }

                case 316: {
                    // XOR: RA = RS ^ RB.
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    cpu.gpr[ra] = source ^ b;

                    break;
                }

                case 444: {
                    // OR: RA = RS | RB.
                    const uint32_t source =
                        static_cast<uint32_t>(cpu.gpr[rt]);

                    cpu.gpr[ra] = source | b;

                    break;
                }

                case 266: {
                    // ADD: RT = RA + RB.
                    cpu.gpr[rt] = a + b;

                    break;
                }

                case 40: {
                    // SUBF: RT = RB - RA.
                    cpu.gpr[rt] = b - a;

                    break;
                }

                case 235: {
                    // MULLW: multiplicação de 32 bits.
                    cpu.gpr[rt] = a * b;

                    break;
                }

                case 536: {
                    // SRW: RA = RS >> RB.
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
            // LWZ: leitura de memória.
            if (!memory.read32(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case 36: {
            // STW: escrita na memória.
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
