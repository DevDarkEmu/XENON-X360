#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeCNTLZW(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (26u << 1) |
           (record ? 1u : 0u);
}

static void testCNTLZWZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.pc = 0x1000;

    const uint32_t instruction = encodeCNTLZW(3, 4);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 32);
    assert(cpu.pc == 0x1004);
}

static void testCNTLZWFirstBitSet() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x80000000u;

    const uint32_t instruction = encodeCNTLZW(3, 4);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 0);
}

static void testCNTLZWLeadingZeros() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x00100000u;

    const uint32_t instruction = encodeCNTLZW(3, 4);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 11);
}

static void testCNTLZWNegativeWord() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFF80000000ULL;

    const uint32_t instruction = encodeCNTLZW(3, 4);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 0);
}

static void testCNTLZWRecord() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x00000001u;
    cpu.pc = 0x2000;

    const uint32_t instruction = encodeCNTLZW(3, 4, true);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 31);
    assert((cpu.cr >> 28) == 0x4);
    assert(cpu.pc == 0x2004);
}

static void testCNTLZWRecordZero() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;

    const uint32_t instruction = encodeCNTLZW(3, 4, true);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 32);
    assert((cpu.cr >> 28) == 0x4);
}

static void testCNTLZWPreservesCRWithoutRecord() {
    CpuState cpu;
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x00000001u;
    cpu.cr = 0x12345678u;

    const uint32_t instruction = encodeCNTLZW(3, 4, false);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 31);
    assert(cpu.cr == 0x12345678u);
}

int main() {
    testCNTLZWZero();
    testCNTLZWFirstBitSet();
    testCNTLZWLeadingZeros();
    testCNTLZWNegativeWord();
    testCNTLZWRecord();
    testCNTLZWRecordZero();
    testCNTLZWPreservesCRWithoutRecord();

    std::cout << "All CNTLZW runtime tests passed!\n";

    return 0;
}
