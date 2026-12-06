#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cstdint>
#include <limits>

namespace Xenon {

CpuStepResult PowerPCInterpreter::execute(
    CpuState& cpu,
    uint32_t instruction
) const {

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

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

            cpu.cr = (cpu.cr & 0x0FFFFFFFu) | (condition << 28);
        };

    const auto updateCr0_64 =
        [&cpu](uint64_t result) {

            uint32_t condition = 0;

            if ((result & 0x8000000000000000ULL) != 0) {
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

            cpu.cr = (cpu.cr & 0x0FFFFFFFu) | (condition << 28);
        };

    const auto updateCompareField =
        [&cpu, &decoded](uint32_t condition) {

            const uint32_t shift = 28u - (decoded.bf * 4u);
            const uint32_t mask = 0xFu << shift;
            const uint32_t so = (cpu.xer >> 31) & 1u;

            condition |= so;
            cpu.cr = (cpu.cr & ~mask) | (condition << shift);
        };

    const auto branchCondition =
        [&cpu, &decoded](bool decrementCtr) -> bool {

            const uint32_t bo = decoded.bo;
            const uint32_t bi = decoded.bi;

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

    switch (decoded.type) {

        // SUBFIC: RT = SignExtend(SIMM) - RA.
        case PowerPCInstructionType::SUBFIC: {

            const uint64_t a = cpu.gpr[decoded.ra];

            const int64_t signedImmediate =
                static_cast<int64_t>(decoded.immediate);

            const uint64_t immediate =
                static_cast<uint64_t>(signedImmediate);

            const uint64_t result = immediate - a;

            const bool carryOut = immediate >= a;

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ADDI: {

            const uint32_t base =
                (decoded.ra == 0)
                ? 0
                : static_cast<uint32_t>(cpu.gpr[decoded.ra]);

            cpu.gpr[decoded.rt] =
                base + static_cast<uint32_t>(decoded.immediate);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ADDIS: {

            const uint32_t base =
                (decoded.ra == 0)
                ? 0
                : static_cast<uint32_t>(cpu.gpr[decoded.ra]);

            const uint32_t shiftedImmediate =
                static_cast<uint32_t>(decoded.immediate) << 16;

            cpu.gpr[decoded.rt] = base + shiftedImmediate;

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // MULLI: RT = GPR[RA] * SignExtend(SIMM).
        case PowerPCInstructionType::MULLI: {

            const uint64_t a = cpu.gpr[decoded.ra];

            const int64_t signedImmediate =
                static_cast<int64_t>(decoded.immediate);

            const uint64_t immediate =
                static_cast<uint64_t>(signedImmediate);

            const uint64_t result = a * immediate;

            cpu.gpr[decoded.rt] = result;

            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ORI: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            const uint32_t immediate =
                static_cast<uint32_t>(decoded.immediate) & 0xFFFFu;

            cpu.gpr[decoded.ra] = source | immediate;

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ORIS: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            const uint32_t immediate =
                static_cast<uint32_t>(decoded.immediate) & 0xFFFFu;

            cpu.gpr[decoded.ra] = source | (immediate << 16);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::XORI: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            const uint32_t immediate =
                static_cast<uint32_t>(decoded.immediate) & 0xFFFFu;

            cpu.gpr[decoded.ra] = source ^ immediate;

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::XORIS: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            const uint32_t immediate =
                static_cast<uint32_t>(decoded.immediate) & 0xFFFFu;

            cpu.gpr[decoded.ra] = source ^ (immediate << 16);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ANDI: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            const uint32_t immediate =
                static_cast<uint32_t>(decoded.immediate) & 0xFFFFu;

            const uint32_t result = source & immediate;

            cpu.gpr[decoded.ra] = result;
            updateCr0(result);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ANDIS: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            const uint32_t immediate =
                static_cast<uint32_t>(decoded.immediate) & 0xFFFFu;

            const uint32_t result = source & (immediate << 16);

            cpu.gpr[decoded.ra] = result;
            updateCr0(result);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::CMPI: {

            uint32_t condition = 0;

            if (decoded.compare64) {

                const int64_t left =
                    static_cast<int64_t>(cpu.gpr[decoded.ra]);

                const int64_t right =
                    static_cast<int64_t>(decoded.immediate);

                if (left < right) condition = 0x8;
                else if (left > right) condition = 0x4;
                else condition = 0x2;
            }
            else {

                const int32_t left =
                    static_cast<int32_t>(
                        static_cast<uint32_t>(cpu.gpr[decoded.ra])
                    );

                const int32_t right = decoded.immediate;

                if (left < right) condition = 0x8;
                else if (left > right) condition = 0x4;
                else condition = 0x2;
            }

            updateCompareField(condition);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::CMPLI: {

            uint32_t condition = 0;

            if (decoded.compare64) {

                const uint64_t left = cpu.gpr[decoded.ra];

                const uint64_t right =
                    static_cast<uint64_t>(
                        static_cast<uint32_t>(decoded.immediate)
                    );

                if (left < right) condition = 0x8;
                else if (left > right) condition = 0x4;
                else condition = 0x2;
            }
            else {

                const uint32_t left =
                    static_cast<uint32_t>(cpu.gpr[decoded.ra]);

                const uint32_t right =
                    static_cast<uint32_t>(decoded.immediate);

                if (left < right) condition = 0x8;
                else if (left > right) condition = 0x4;
                else condition = 0x2;
            }

            updateCompareField(condition);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::CMPL: {

            uint32_t condition = 0;

            if (decoded.compare64) {

                const uint64_t left = cpu.gpr[decoded.ra];
                const uint64_t right = cpu.gpr[decoded.rb];

                if (left < right) condition = 0x8;
                else if (left > right) condition = 0x4;
                else condition = 0x2;
            }
            else {

                const uint32_t left =
                    static_cast<uint32_t>(cpu.gpr[decoded.ra]);

                const uint32_t right =
                    static_cast<uint32_t>(cpu.gpr[decoded.rb]);

                if (left < right) condition = 0x8;
                else if (left > right) condition = 0x4;
                else condition = 0x2;
            }

            updateCompareField(condition);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::B: {

            const uint32_t oldPc = static_cast<uint32_t>(cpu.pc);

            const uint32_t target = decoded.absolute
                ? static_cast<uint32_t>(decoded.branchDisplacement)
                : oldPc + static_cast<uint32_t>(decoded.branchDisplacement);

            if (decoded.link) {
                cpu.lr = oldPc + 4;
            }

            cpu.pc = target;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::BC: {

            const uint32_t oldPc = static_cast<uint32_t>(cpu.pc);

            if (branchCondition(true)) {

                const uint32_t target = decoded.absolute
                    ? static_cast<uint32_t>(decoded.branchDisplacement)
                    : oldPc + static_cast<uint32_t>(decoded.branchDisplacement);

                if (decoded.link) {
                    cpu.lr = oldPc + 4;
                }

                cpu.pc = target;
            }
            else {
                cpu.pc = oldPc + 4;
            }

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::BCLR: {

            const uint32_t oldPc = static_cast<uint32_t>(cpu.pc);
            const uint32_t target = static_cast<uint32_t>(cpu.lr) & ~0x03u;

            if (branchCondition(true)) {

                if (decoded.link) {
                    cpu.lr = oldPc + 4;
                }

                cpu.pc = target;
            }
            else {
                cpu.pc = oldPc + 4;
            }

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::BCCTR: {

            const uint32_t oldPc = static_cast<uint32_t>(cpu.pc);

            if ((decoded.bo & 0x04) == 0) {
                return CpuStepResult::UnsupportedInstruction;
            }

            const uint32_t target =
                static_cast<uint32_t>(cpu.ctr) & ~0x03u;

            if (branchCondition(false)) {

                if (decoded.link) {
                    cpu.lr = oldPc + 4;
                }

                cpu.pc = target;
            }
            else {
                cpu.pc = oldPc + 4;
            }

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::CMP: {

            uint32_t condition = 0;

            if (decoded.compare64) {

                const int64_t left =
                    static_cast<int64_t>(cpu.gpr[decoded.ra]);

                const int64_t right =
                    static_cast<int64_t>(cpu.gpr[decoded.rb]);

                if (left < right) condition = 0x8;
                else if (left > right) condition = 0x4;
                else condition = 0x2;
            }
            else {

                const int32_t left =
                    static_cast<int32_t>(
                        static_cast<uint32_t>(cpu.gpr[decoded.ra])
                    );

                const int32_t right =
                    static_cast<int32_t>(
                        static_cast<uint32_t>(cpu.gpr[decoded.rb])
                    );

                if (left < right) condition = 0x8;
                else if (left > right) condition = 0x4;
                else condition = 0x2;
            }

            updateCompareField(condition);

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ADD: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t b = cpu.gpr[decoded.rb];
            const uint64_t result = a + b;

            cpu.gpr[decoded.rt] = result;

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ADDC: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t b = cpu.gpr[decoded.rb];
            const uint64_t result = a + b;
            const bool carryOut = result < a;

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ADDE: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t b = cpu.gpr[decoded.rb];
            const uint64_t carryIn = (cpu.xer >> 29) & 1u;

            const uint64_t partialResult = a + b;
            const bool carryAB = partialResult < a;

            const uint64_t result = partialResult + carryIn;
            const bool carryInOverflow = result < partialResult;
            const bool carryOut = carryAB || carryInOverflow;

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ADDZE: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t carryIn = (cpu.xer >> 29) & 1u;
            const uint64_t result = a + carryIn;
            const bool carryOut = result < a;

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::ADDME: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t carryIn = (cpu.xer >> 29) & 1u;
            const uint64_t minusOne =
                std::numeric_limits<uint64_t>::max();

            const uint64_t partialResult = a + minusOne;
            const bool carryAB = partialResult < a;

            const uint64_t result = partialResult + carryIn;
            const bool carryInOverflow = result < partialResult;
            const bool carryOut = carryAB || carryInOverflow;

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::SUBF: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t b = cpu.gpr[decoded.rb];
            const uint64_t result = b - a;

            cpu.gpr[decoded.rt] = result;

            if (decoded.record) {

                uint32_t condition = 0;

                if ((result & 0x8000000000000000ULL) != 0) {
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

                cpu.cr = (cpu.cr & 0x0FFFFFFFu) | (condition << 28);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::SUBFC: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t b = cpu.gpr[decoded.rb];
            const uint64_t result = b - a;
            const bool carryOut = b >= a;

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::SUBFE: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t b = cpu.gpr[decoded.rb];
            const uint64_t carryIn = (cpu.xer >> 29) & 1u;
            const uint64_t borrowIn = 1u - carryIn;

            const uint64_t result = b - a - borrowIn;

            const bool carryOut =
                (borrowIn == 0)
                ? (b >= a)
                : (b > a);

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // SUBFZE: RT = ~GPR[RA] + XER[CA].
        case PowerPCInstructionType::SUBFZE: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t carryIn = (cpu.xer >> 29) & 1u;

            const uint64_t result = (~a) + carryIn;

            const bool carryOut =
                (carryIn != 0) && (a == 0);

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // SUBFME: RT = ~GPR[RA] - 1 + XER[CA].
        case PowerPCInstructionType::SUBFME: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t carryIn = (cpu.xer >> 29) & 1u;

            const uint64_t result =
                (~a) - 1u + carryIn;

            const bool carryOut =
                (carryIn != 0) ||
                (a != std::numeric_limits<uint64_t>::max());

            cpu.gpr[decoded.rt] = result;

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carryOut ? carryBit : 0u);

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // NEG: RT = -GPR[RA].
        case PowerPCInstructionType::NEG: {

            const uint64_t a = cpu.gpr[decoded.ra];

            const uint64_t result = 0u - a;

            cpu.gpr[decoded.rt] = result;

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::MULLD: {

            const uint64_t a = cpu.gpr[decoded.ra];
            const uint64_t b = cpu.gpr[decoded.rb];
            const uint64_t result = a * b;

            cpu.gpr[decoded.rt] = result;

            if (decoded.record) {

                uint32_t condition = 0;

                if ((result & 0x8000000000000000ULL) != 0) {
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

                cpu.cr = (cpu.cr & 0x0FFFFFFFu) | (condition << 28);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::DIVW: {

            const int32_t dividend =
                static_cast<int32_t>(
                    static_cast<uint32_t>(cpu.gpr[decoded.ra])
                );

            const int32_t divisor =
                static_cast<int32_t>(
                    static_cast<uint32_t>(cpu.gpr[decoded.rb])
                );

            int32_t result = 0;

            const bool divideByZero = divisor == 0;

            const bool overflow =
                dividend == std::numeric_limits<int32_t>::min() &&
                divisor == -1;

            if (!divideByZero && !overflow) {
                result = dividend / divisor;
            }

            cpu.gpr[decoded.rt] =
                static_cast<uint64_t>(static_cast<int64_t>(result));

            if (decoded.record) {
                updateCr0(static_cast<uint32_t>(result));
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::DIVWU: {

            const uint32_t dividend =
                static_cast<uint32_t>(cpu.gpr[decoded.ra]);

            const uint32_t divisor =
                static_cast<uint32_t>(cpu.gpr[decoded.rb]);

            const uint32_t result =
                (divisor == 0) ? 0 : dividend / divisor;

            cpu.gpr[decoded.rt] = result;

            if (decoded.record) {
                updateCr0(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // DIVD: divisão de 64 bits com sinal.
        case PowerPCInstructionType::DIVD: {

            const int64_t dividend =
                static_cast<int64_t>(cpu.gpr[decoded.ra]);

            const int64_t divisor =
                static_cast<int64_t>(cpu.gpr[decoded.rb]);

            int64_t result = 0;

            const bool divideByZero = divisor == 0;

            const bool overflow =
                dividend == std::numeric_limits<int64_t>::min() &&
                divisor == -1;

            if (!divideByZero && !overflow) {
                result = dividend / divisor;
            }

            cpu.gpr[decoded.rt] =
                static_cast<uint64_t>(result);

            if (decoded.record) {
                updateCr0_64(static_cast<uint64_t>(result));
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // DIVDU: divisão de 64 bits sem sinal.
        case PowerPCInstructionType::DIVDU: {

            const uint64_t dividend =
                cpu.gpr[decoded.ra];

            const uint64_t divisor =
                cpu.gpr[decoded.rb];

            const uint64_t result =
                (divisor == 0)
                ? 0
                : dividend / divisor;

            cpu.gpr[decoded.rt] = result;

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::SRAWI: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            const uint32_t shift = decoded.rb & 0x1Fu;

            const bool negative = (source & 0x80000000u) != 0;

            uint32_t result = source;
            bool carry = false;

            if (shift != 0) {

                result = source >> shift;

                if (negative) {

                    result |= (~uint32_t{0}) << (32u - shift);

                    const uint32_t discardedMask =
                        (uint32_t{1} << shift) - 1u;

                    carry = (source & discardedMask) != 0;
                }
            }

            cpu.gpr[decoded.ra] =
                static_cast<uint64_t>(
                    static_cast<int64_t>(
                        static_cast<int32_t>(result)
                    )
                );

            const uint32_t carryBit = 1u << 29;

            cpu.xer = (cpu.xer & ~carryBit) |
                (carry ? carryBit : 0u);

            if (decoded.record) {
                updateCr0(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // CNTLZW: conta os zeros à esquerda de uma palavra de 32 bits.
        case PowerPCInstructionType::CNTLZW: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            uint32_t result = 0;

            if (source == 0) {
                result = 32;
            }
            else {
                uint32_t value = source;

                while ((value & 0x80000000u) == 0) {
                    ++result;
                    value <<= 1;
                }
            }

            cpu.gpr[decoded.ra] = result;

            if (decoded.record) {
                updateCr0(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // CNTLZD: conta os zeros à esquerda de uma doubleword de 64 bits.
        case PowerPCInstructionType::CNTLZD: {

            const uint64_t source = cpu.gpr[decoded.rt];

            uint32_t result = 0;

            if (source == 0) {
                result = 64;
            }
            else {
                uint64_t value = source;

                while ((value & 0x8000000000000000ULL) == 0) {
                    ++result;
                    value <<= 1;
                }
            }

            cpu.gpr[decoded.ra] = result;

            if (decoded.record) {
                updateCr0(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // EXTSW: estende o sinal de uma palavra de 32 bits para 64 bits.
        case PowerPCInstructionType::EXTSW: {

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[decoded.rt]);

            const int64_t signedResult =
                static_cast<int64_t>(
                    static_cast<int32_t>(source)
                );

            const uint64_t result =
                static_cast<uint64_t>(signedResult);

            cpu.gpr[decoded.ra] = result;

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        // EXTSH: estende o sinal de um halfword de 16 bits para 64 bits.
        case PowerPCInstructionType::EXTSH: {

            const uint16_t source =
                static_cast<uint16_t>(cpu.gpr[decoded.rt]);

            const int64_t signedResult =
                static_cast<int64_t>(
                    static_cast<int16_t>(source)
                );

            const uint64_t result =
                static_cast<uint64_t>(signedResult);

            cpu.gpr[decoded.ra] = result;

            if (decoded.record) {
                updateCr0_64(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::SLW:
        case PowerPCInstructionType::AND:
        case PowerPCInstructionType::ANDC:
        case PowerPCInstructionType::NAND:
        case PowerPCInstructionType::NOR:
        case PowerPCInstructionType::ORC:
        case PowerPCInstructionType::EQV:
        case PowerPCInstructionType::XOR:
        case PowerPCInstructionType::OR:
        case PowerPCInstructionType::MULLW:
        case PowerPCInstructionType::SRW:
        case PowerPCInstructionType::SRAW: {

            const uint32_t a =
                static_cast<uint32_t>(cpu.gpr[decoded.ra]);

            const uint32_t b =
                static_cast<uint32_t>(cpu.gpr[decoded.rb]);

            const uint32_t rt = decoded.rt;

            const uint32_t source =
                static_cast<uint32_t>(cpu.gpr[rt]);

            uint32_t result = 0;

            switch (decoded.type) {

                case PowerPCInstructionType::SLW: {

                    const uint32_t shift = b & 0x3Fu;

                    result = (shift & 0x20u)
                        ? 0
                        : source << shift;

                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::AND: {

                    result = source & b;
                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::ANDC: {

                    result = source & ~b;
                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::NAND: {

                    result = ~(source & b);
                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::NOR: {

                    result = ~(source | b);
                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::ORC: {

                    result = source | ~b;
                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::EQV: {

                    result = ~(source ^ b);
                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::XOR: {

                    result = source ^ b;
                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::OR: {

                    result = source | b;
                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                // MULLW: multiplica palavras de 32 bits com sinal
                // e estende o resultado para 64 bits.
                case PowerPCInstructionType::MULLW: {

                    const int64_t signedA =
                        static_cast<int32_t>(a);

                    const int64_t signedB =
                        static_cast<int32_t>(b);

                    const int64_t product = signedA * signedB;

                    const int32_t wordResult =
                        static_cast<int32_t>(
                            static_cast<uint32_t>(product)
                        );

                    result = static_cast<uint32_t>(wordResult);

                    cpu.gpr[rt] =
                        static_cast<uint64_t>(
                            static_cast<int64_t>(wordResult)
                        );

                    break;
                }

                case PowerPCInstructionType::SRW: {

                    const uint32_t shift = b & 0x3Fu;

                    result = (shift & 0x20u)
                        ? 0
                        : source >> shift;

                    cpu.gpr[decoded.ra] = result;
                    break;
                }

                case PowerPCInstructionType::SRAW: {

                    const uint32_t shift = b & 0x3Fu;
                    const bool negative =
                        (source & 0x80000000u) != 0;

                    bool carry = false;

                    if (shift == 0) {
                        result = source;
                    }
                    else if (shift < 32) {

                        result = source >> shift;

                        if (negative) {

                            result |=
                                (~uint32_t{0}) << (32u - shift);

                            const uint32_t discardedMask =
                                (uint32_t{1} << shift) - 1u;

                            carry = (source & discardedMask) != 0;
                        }
                    }
                    else {

                        result = negative ? 0xFFFFFFFFu : 0u;

                        carry = negative && (source != 0xFFFFFFFFu);
                    }

                    cpu.gpr[decoded.ra] =
                        static_cast<uint64_t>(
                            static_cast<int64_t>(
                                static_cast<int32_t>(result)
                            )
                        );

                    const uint32_t carryBit = 1u << 29;

                    cpu.xer = (cpu.xer & ~carryBit) |
                        (carry ? carryBit : 0u);

                    break;
                }

                default:
                    return CpuStepResult::UnsupportedInstruction;
            }

            if (decoded.record) {
                updateCr0(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::MULHW: {

            const int64_t a =
                static_cast<int32_t>(
                    static_cast<uint32_t>(cpu.gpr[decoded.ra])
                );

            const int64_t b =
                static_cast<int32_t>(
                    static_cast<uint32_t>(cpu.gpr[decoded.rb])
                );

            const int64_t product = a * b;

            const uint32_t result =
                static_cast<uint32_t>(
                    static_cast<uint64_t>(product) >> 32
                );

            cpu.gpr[decoded.rt] = result;

            if (decoded.record) {
                updateCr0(result);
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::MULHWU: {

            const uint64_t a =
                static_cast<uint32_t>(cpu.gpr[decoded.ra]);

            const uint64_t b =
                static_cast<uint32_t>(cpu.gpr[decoded.rb]);

            const uint64_t product = a * b;

            const uint32_t result =
                static_cast<uint32_t>(product >> 32);

            cpu.gpr[decoded.rt] = result;

            if (decoded.record) {
                updateCr0(result);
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

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    const uint32_t rt = decoded.rt;
    const uint32_t ra = decoded.ra;
    const int32_t displacement = decoded.immediate;

    const uint32_t base =
        (ra == 0)
        ? 0
        : static_cast<uint32_t>(cpu.gpr[ra]);

    const uint32_t address =
        base + static_cast<uint32_t>(displacement);

    switch (decoded.type) {

        case PowerPCInstructionType::LWZ: {

            uint32_t value = 0;

            if (!memory.read32(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::LBZ: {

            uint8_t value = 0;

            if (!memory.read8(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::LBZU: {

            if (ra == 0 || ra == rt) {
                return CpuStepResult::UnsupportedInstruction;
            }

            uint8_t value = 0;

            if (!memory.read8(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.gpr[ra] = address;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::LHZ: {

            uint16_t value = 0;

            if (!memory.read16(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::LHZU: {

            if (ra == 0 || ra == rt) {
                return CpuStepResult::UnsupportedInstruction;
            }

            uint16_t value = 0;

            if (!memory.read16(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[rt] = value;
            cpu.gpr[ra] = address;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::STW: {

            const uint32_t value =
                static_cast<uint32_t>(cpu.gpr[rt]);

            if (!memory.write32(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::STB: {

            const uint8_t value =
                static_cast<uint8_t>(cpu.gpr[rt]);

            if (!memory.write8(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::STBU: {

            if (ra == 0) {
                return CpuStepResult::UnsupportedInstruction;
            }

            const uint8_t value =
                static_cast<uint8_t>(cpu.gpr[rt]);

            if (!memory.write8(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.gpr[ra] = address;
            cpu.pc += 4;

            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::STH: {

            const uint16_t value =
                static_cast<uint16_t>(cpu.gpr[rt]);

            if (!memory.write16(address, value)) {
                return CpuStepResult::MemoryAccessError;
            }

            cpu.pc += 4;
            return CpuStepResult::Executed;
        }

        case PowerPCInstructionType::STHU: {

            if (ra == 0) {
                return CpuStepResult::UnsupportedInstruction;
            }

            const uint16_t value =
                static_cast<uint16_t>(cpu.gpr[rt]);

            if (!memory.write16(address, value)) {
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
