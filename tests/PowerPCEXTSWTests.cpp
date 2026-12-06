#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeEXTSW(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (986u << 1) |
           (record ? 1u : 0u);
}

static void testEXTSWPositive() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x7FFFFFFF;

    const auto result =
        interpreter.execute(cpu, encodeEXTSW(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x000000007FFFFFFFULL);
    assert(cpu.pc == 4);
}

static void testEXTSWNegative() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x80000000;

    const auto result =
        interpreter.execute(cpu, encodeEXTSW(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFF80000000ULL);
}

static void testEXTSWNegativeTwo() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFE;

    const auto result =
        interpreter.execute(cpu, encodeEXTSW(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFEULL);
}

static void testEXTSWZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSW(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
}

static void testEXTSWRecordNegative() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x80000000;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSW(3, 4, true));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFF80000000ULL);
    assert((cpu.cr >> 28) == 0x8);
}

static void testEXTSWRecordZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSW(3, 4, true));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert((cpu.cr >> 28) == 0x2);
}

static void testEXTSWWithoutRecordPreservesCR() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFE;
    cpu.cr = 0x12345678;

    const auto result =
        interpreter.execute(cpu, encodeEXTSW(3, 4, false));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFEULL);
    assert(cpu.cr == 0x12345678);
}

int main() {
    testEXTSWPositive();
    testEXTSWNegative();
    testEXTSWNegativeTwo();
    testEXTSWZero();
    testEXTSWRecordNegative();
    testEXTSWRecordZero();
    testEXTSWWithoutRecordPreservesCR();

    std::cout << "All EXTSW runtime tests passed!\n";

    return 0;
}
