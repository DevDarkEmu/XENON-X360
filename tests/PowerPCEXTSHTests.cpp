#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeEXTSH(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (922u << 1) |
           (record ? 1u : 0u);
}

static void testEXTSHPositive() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x7FFF;

    const auto result =
        interpreter.execute(cpu, encodeEXTSH(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x0000000000007FFFULL);
    assert(cpu.pc == 4);
}

static void testEXTSHNegative() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x8000;

    const auto result =
        interpreter.execute(cpu, encodeEXTSH(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFF8000ULL);
}

static void testEXTSHNegativeOne() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFF;

    const auto result =
        interpreter.execute(cpu, encodeEXTSH(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
}

static void testEXTSHZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSH(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
}

static void testEXTSHIgnoresUpperBits() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x123456789ABC8000ULL;

    const auto result =
        interpreter.execute(cpu, encodeEXTSH(3, 4));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFF8000ULL);
}

static void testEXTSHRecordNegative() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x8000;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSH(3, 4, true));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFF8000ULL);
    assert((cpu.cr >> 28) == 0x8);
}

static void testEXTSHRecordZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, encodeEXTSH(3, 4, true));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert((cpu.cr >> 28) == 0x2);
}

static void testEXTSHWithoutRecordPreservesCR() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFF;
    cpu.cr = 0x12345678;

    const auto result =
        interpreter.execute(cpu, encodeEXTSH(3, 4, false));

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
    assert(cpu.cr == 0x12345678);
}

int main() {
    testEXTSHPositive();
    testEXTSHNegative();
    testEXTSHNegativeOne();
    testEXTSHZero();
    testEXTSHIgnoresUpperBits();
    testEXTSHRecordNegative();
    testEXTSHRecordZero();
    testEXTSHWithoutRecordPreservesCR();

    std::cout << "All EXTSH runtime tests passed!\n";

    return 0;
}
