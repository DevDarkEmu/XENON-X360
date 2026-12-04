#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>

using namespace Xenon;

namespace {

constexpr uint64_t CARRY_BIT = 1ULL << 29;

uint32_t encodeSUBFIC(
    uint32_t rt,
    uint32_t ra,
    int16_t immediate
) {
    return (8u << 26) |
           (rt << 21) |
           (ra << 16) |
           static_cast<uint16_t>(immediate);
}

void testSUBFICPositiveImmediate() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;
    cpu.gpr[4] = 3;

    const uint32_t instruction =
        encodeSUBFIC(3, 4, 10);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 7);
    assert((cpu.xer & CARRY_BIT) != 0);
    assert(cpu.pc == 0x1004);
}

void testSUBFICNegativeResult() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x2000;
    cpu.gpr[4] = 15;

    const uint32_t instruction =
        encodeSUBFIC(3, 4, 10);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);

    assert(
        cpu.gpr[3] ==
        std::numeric_limits<uint64_t>::max() - 4
    );

    assert((cpu.xer & CARRY_BIT) == 0);
    assert(cpu.pc == 0x2004);
}

void testSUBFICNegativeImmediate() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x3000;
    cpu.gpr[6] = 3;

    const uint32_t instruction =
        encodeSUBFIC(5, 6, -5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);

    assert(
        cpu.gpr[5] ==
        std::numeric_limits<uint64_t>::max() - 7
    );

    assert((cpu.xer & CARRY_BIT) != 0);
    assert(cpu.pc == 0x3004);
}

void testSUBFICNegativeImmediateCarryClear() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;

    cpu.gpr[6] =
        std::numeric_limits<uint64_t>::max();

    const uint32_t instruction =
        encodeSUBFIC(5, 6, -5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);

    assert(cpu.gpr[5] ==
        std::numeric_limits<uint64_t>::max() - 4);

    assert((cpu.xer & CARRY_BIT) == 0);
    assert(cpu.pc == 0x4004);
}

void testSUBFICCarryPreservation() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x5000;
    cpu.gpr[4] = 2;

    const uint32_t originalXer = 0xA5A5A5A5u;

    cpu.xer = originalXer;

    const uint32_t instruction =
        encodeSUBFIC(3, 4, 10);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 8);

    const uint32_t expectedXer =
        (originalXer & ~static_cast<uint32_t>(CARRY_BIT)) |
        static_cast<uint32_t>(CARRY_BIT);

    assert(cpu.xer == expectedXer);
    assert(cpu.pc == 0x5004);
}

void testSUBFICZeroResult() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x6000;
    cpu.gpr[4] = 10;

    const uint32_t instruction =
        encodeSUBFIC(3, 4, 10);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert((cpu.xer & CARRY_BIT) != 0);
    assert(cpu.pc == 0x6004);
}

}

int main() {

    testSUBFICPositiveImmediate();
    testSUBFICNegativeResult();
    testSUBFICNegativeImmediate();
    testSUBFICNegativeImmediateCarryClear();
    testSUBFICCarryPreservation();
    testSUBFICZeroResult();

    std::cout
        << "SUBFIC Runtime Tests Passed!"
        << std::endl;

    return 0;
}
