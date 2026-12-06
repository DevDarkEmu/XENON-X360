#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeEXTSB(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (954u << 1) |
           (record ? 1u : 0u);
}

static void testEXTSBPositive() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x7F;

    const auto result =
        interpreter.execute(cpu, encodeEXTSB(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x7FULL);
    assert(cpu.pc == 4);
}

static void testEXTSBNegative() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x80;

    const auto result =
        interpreter.execute(cpu, encodeEXTSB(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFF80ULL);
}

static void testEXTSBNegativeOne() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFF;

    const auto result =
        interpreter.execute(cpu, encodeEXTSB(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
}

static void testEXTSBZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSB(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
}

static void testEXTSBIgnoresUpperBits() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x123456789ABCDE80ULL;

    const auto result =
        interpreter.execute(cpu, encodeEXTSB(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFF80ULL);
}

static void testEXTSBRecordNegative() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x80;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSB(3, 4, true));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFF80ULL);
    assert((cpu.cr >> 28) == 0x8);
}

static void testEXTSBRecordZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSB(3, 4, true));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert((cpu.cr >> 28) == 0x2);
}

static void testEXTSBWithoutRecordPreservesCR() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFF;
    cpu.cr = 0x12345678;

    const auto result =
        interpreter.execute(cpu, encodeEXTSB(3, 4, false));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
    assert(cpu.cr == 0x12345678);
}

int main() {
    testEXTSBPositive();
    testEXTSBNegative();
    testEXTSBNegativeOne();
    testEXTSBZero();
    testEXTSBIgnoresUpperBits();
    testEXTSBRecordNegative();
    testEXTSBRecordZero();
    testEXTSBWithoutRecordPreservesCR();

    std::cout << "All EXTSB runtime tests passed!\n";
    return 0;
}
