
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>

using namespace Xenon;

static uint32_t makeSUBFME(
    uint32_t rt,
    uint32_t ra,
    bool record = false
) {
    return (31u << 26) |
           (rt << 21) |
           (ra << 16) |
           (232u << 1) |
           (record ? 1u : 0u);
}

static void testSUBFMEWithoutCarry() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;
    cpu.gpr[4] = 5;
    cpu.xer = 0;

    const uint32_t instruction = makeSUBFME(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFF9ULL);
    assert(((cpu.xer >> 29) & 1u) == 1u);
    assert(cpu.pc == 0x1004);
}

static void testSUBFMEWithCarry() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.pc = 0x2000;
    cpu.gpr[4] = 5;
    cpu.xer = (1u << 29);

    const uint32_t instruction = makeSUBFME(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFAULL);
    assert(((cpu.xer >> 29) & 1u) == 1u);
    assert(cpu.pc == 0x2004);
}

static void testSUBFMECarryPreservation() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.pc = 0x3000;
    cpu.gpr[4] = 0;
    cpu.xer = 0xA0000000u;

    const uint32_t instruction = makeSUBFME(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);

    assert((cpu.xer & ~(1u << 29)) ==
           (0xA0000000u & ~(1u << 29)));

    assert(((cpu.xer >> 29) & 1u) == 1u);
    assert(cpu.pc == 0x3004);
}

static void testSUBFMERecord() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 0;
    cpu.xer = (1u << 29);

    const uint32_t instruction = makeSUBFME(3, 4, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);

    const uint32_t cr0 = (cpu.cr >> 28) & 0xFu;

    assert((cr0 & 0x8u) != 0);
    assert(cpu.pc == 0x4004);
}

static void testSUBFMEZeroCarryResult() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.pc = 0x5000;
    cpu.gpr[4] = std::numeric_limits<uint64_t>::max();
    cpu.xer = 0;

    const uint32_t instruction = makeSUBFME(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
    assert(((cpu.xer >> 29) & 1u) == 0u);
    assert(cpu.pc == 0x5004);
}

int main() {
    testSUBFMEWithoutCarry();
    testSUBFMEWithCarry();
    testSUBFMECarryPreservation();
    testSUBFMERecord();
    testSUBFMEZeroCarryResult();

    std::cout << "SUBFME Runtime Tests Passed!" << std::endl;

    return 0;
}
