#include "PowerPCInterpreter.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeNEG(
    uint8_t rt,
    uint8_t ra,
    bool record = false
) {
    return
        (31u << 26) |
        (static_cast<uint32_t>(rt) << 21) |
        (static_cast<uint32_t>(ra) << 16) |
        (104u << 1) |
        (record ? 1u : 0u);
}

void testNEGPositiveValue() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;
    cpu.gpr[4] = 10;

    const uint32_t instruction = encodeNEG(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFF6ULL);
    assert(cpu.pc == 0x1004);
}

void testNEGNegativeValue() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x2000;
    cpu.gpr[4] = 0xFFFFFFFFFFFFFFF6ULL;

    const uint32_t instruction = encodeNEG(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert(cpu.pc == 0x2004);
}

void testNEGZero() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x3000;
    cpu.gpr[4] = 0;

    const uint32_t instruction = encodeNEG(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert(cpu.pc == 0x3004);
}

void testNEG64BitValue() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 0x0000000100000000ULL;

    const uint32_t instruction = encodeNEG(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFF00000000ULL);
    assert(cpu.pc == 0x4004);
}

void testNEGRecordPositive() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.cr = 0x01234567;

    const uint32_t instruction = encodeNEG(3, 4, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFF6ULL);
    assert((cpu.cr >> 28) == 0x8);
    assert((cpu.cr & 0x0FFFFFFFu) == 0x01234567u);
}

void testNEGRecordNegative() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFF6ULL;

    const uint32_t instruction = encodeNEG(3, 4, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert((cpu.cr >> 28) == 0x4);
}

void testNEGRecordZero() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;

    const uint32_t instruction = encodeNEG(3, 4, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert((cpu.cr >> 28) == 0x2);
}

void testNEGRecordWithSummaryOverflow() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = 1u << 31;

    const uint32_t instruction = encodeNEG(3, 4, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert((cpu.cr >> 28) == 0x9);
}

void testNEGWithoutRecordPreservesCR() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.cr = 0x12345678;

    const uint32_t instruction = encodeNEG(3, 4, false);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.cr == 0x12345678);
}

int main() {

    testNEGPositiveValue();
    testNEGNegativeValue();
    testNEGZero();
    testNEG64BitValue();

    testNEGRecordPositive();
    testNEGRecordNegative();
    testNEGRecordZero();
    testNEGRecordWithSummaryOverflow();

    testNEGWithoutRecordPreservesCR();

    std::cout << "NEG Runtime Tests Passed!" << std::endl;

    return 0;
}
