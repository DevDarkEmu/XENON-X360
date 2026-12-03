#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeSUBF(
    uint32_t rt,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (rt << 21) |
        (ra << 16) |
        (rb << 11) |
        (40u << 1) |
        (record ? 1u : 0u);
}

static void testSUBFExecution() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 10;
    cpu.gpr[4] = 30;
    cpu.pc = 0x1000;

    const uint32_t instruction =
        makeSUBF(5, 3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[5] == 20);
    assert(cpu.pc == 0x1004);
}

static void testSUBFNegativeResult() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 20;
    cpu.gpr[4] = 10;

    const uint32_t instruction =
        makeSUBF(5, 3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);

    assert(
        cpu.gpr[5] ==
        0xFFFFFFFFFFFFFFF6ULL
    );
}

static void testSUBF64BitPreservation() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x100000000ULL;
    cpu.gpr[4] = 0x300000000ULL;

    const uint32_t instruction =
        makeSUBF(5, 3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);

    assert(
        cpu.gpr[5] ==
        0x200000000ULL
    );
}

static void testSUBFRecordPositive() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 10;
    cpu.gpr[4] = 30;

    const uint32_t instruction =
        makeSUBF(5, 3, 4, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[5] == 20);

    const uint32_t cr0 =
        (cpu.cr >> 28) & 0xFu;

    assert((cr0 & 0x4u) != 0);
}

static void testSUBFRecordZero() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 15;
    cpu.gpr[4] = 15;

    const uint32_t instruction =
        makeSUBF(5, 3, 4, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[5] == 0);

    const uint32_t cr0 =
        (cpu.cr >> 28) & 0xFu;

    assert((cr0 & 0x2u) != 0);
}

static void testSUBFRecordNegative() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 20;
    cpu.gpr[4] = 10;

    const uint32_t instruction =
        makeSUBF(5, 3, 4, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);

    assert(
        cpu.gpr[5] ==
        0xFFFFFFFFFFFFFFF6ULL
    );

    const uint32_t cr0 =
        (cpu.cr >> 28) & 0xFu;

    assert((cr0 & 0x8u) != 0);
}

int main() {

    testSUBFExecution();
    testSUBFNegativeResult();
    testSUBF64BitPreservation();
    testSUBFRecordPositive();
    testSUBFRecordZero();
    testSUBFRecordNegative();

    return 0;
}
