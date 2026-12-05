#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeCNTLZD(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (58u << 1) |
           (record ? 1u : 0u);
}

static void testCNTLZDZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;

    const uint32_t instruction = encodeCNTLZD(3, 4);

    const auto result = interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 64);
    assert(cpu.pc == 4);
}

static void testCNTLZDHighestBit() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x8000000000000000ULL;

    const uint32_t instruction = encodeCNTLZD(3, 4);

    const auto result = interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
}

static void testCNTLZDOne() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 1;

    const uint32_t instruction = encodeCNTLZD(3, 4);

    const auto result = interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 63);
}

static void testCNTLZDUpperWord() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x0000000100000000ULL;

    const uint32_t instruction = encodeCNTLZD(3, 4);

    const auto result = interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 31);
}

static void testCNTLZDRecord() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 1;
    cpu.cr = 0;

    const uint32_t instruction = encodeCNTLZD(3, 4, true);

    const auto result = interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 63);
    assert((cpu.cr >> 28) == 0x4);
}

static void testCNTLZDRecordZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.cr = 0;

    const uint32_t instruction = encodeCNTLZD(3, 4, true);

    const auto result = interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 64);
    assert((cpu.cr >> 28) == 0x4);
}

static void testCNTLZDWithoutRecordPreservesCR() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 1;
    cpu.cr = 0x12345678;

    const uint32_t instruction = encodeCNTLZD(3, 4, false);

    const auto result = interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 63);
    assert(cpu.cr == 0x12345678);
}

int main() {
    testCNTLZDZero();
    testCNTLZDHighestBit();
    testCNTLZDOne();
    testCNTLZDUpperWord();
    testCNTLZDRecord();
    testCNTLZDRecordZero();
    testCNTLZDWithoutRecordPreservesCR();

    std::cout << "All CNTLZD runtime tests passed!\n";

    return 0;
}
