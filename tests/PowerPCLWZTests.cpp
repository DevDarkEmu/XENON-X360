#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"
#include "Memory.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeLWZ(
    uint8_t destination,
    uint8_t base,
    int16_t displacement
) {
    return (32u << 26) |
           (static_cast<uint32_t>(destination) << 21) |
           (static_cast<uint32_t>(base) << 16) |
           static_cast<uint16_t>(displacement);
}

static void testLWZPositive() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 32;
    memory.write32(40, 0x12345678);

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZ(3, 4, 8)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x12345678ULL);
    assert(cpu.pc == 4);
}

static void testLWZNegativeDisplacement() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 64;
    memory.write32(60, 0x89ABCDEF);

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZ(3, 4, -4)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x89ABCDEFULL);
    assert(cpu.pc == 4);
}

static void testLWZZeroBase() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    memory.write32(16, 0xABCDEF12);

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZ(5, 0, 16)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[5] == 0xABCDEF12ULL);
    assert(cpu.pc == 4);
}

static void testLWZZeroExtension() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 32;
    memory.write32(32, 0xFFFFFFFF);

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZ(3, 4, 0)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x00000000FFFFFFFFULL);
}

static void testLWZMemoryError() {
    CpuState cpu;
    Memory memory(64);
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x1234;
    cpu.gpr[4] = 60;

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZ(3, 4, 8)
    );

    assert(result == CpuStepResult::MemoryAccessError);
    assert(cpu.gpr[3] == 0x1234);
    assert(cpu.pc == 0);
}

int main() {
    testLWZPositive();
    testLWZNegativeDisplacement();
    testLWZZeroBase();
    testLWZZeroExtension();
    testLWZMemoryError();

    std::cout << "All LWZ runtime tests passed!\n";

    return 0;
}
