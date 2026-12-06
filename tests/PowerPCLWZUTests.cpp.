#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"
#include "Memory.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeLWZU(
    uint8_t destination,
    uint8_t base,
    int16_t displacement
) {
    return (33u << 26) |
           (static_cast<uint32_t>(destination) << 21) |
           (static_cast<uint32_t>(base) << 16) |
           static_cast<uint16_t>(displacement);
}

static void testLWZUPositive() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 32;
    memory.write32(40, 0x12345678);

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZU(3, 4, 8)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x12345678ULL);
    assert(cpu.gpr[4] == 40);
    assert(cpu.pc == 4);
}

static void testLWZUNegativeDisplacement() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 64;
    memory.write32(60, 0x89ABCDEF);

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZU(3, 4, -4)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x89ABCDEFULL);
    assert(cpu.gpr[4] == 60);
    assert(cpu.pc == 4);
}

static void testLWZUZeroExtension() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 32;
    memory.write32(32, 0xFFFFFFFF);

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZU(3, 4, 0)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x00000000FFFFFFFFULL);
    assert(cpu.gpr[4] == 32);
}

static void testLWZUMemoryError() {
    CpuState cpu;
    Memory memory(64);
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x1234;
    cpu.gpr[4] = 60;

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZU(3, 4, 8)
    );

    assert(result == CpuStepResult::MemoryAccessError);
    assert(cpu.gpr[3] == 0x1234);
    assert(cpu.gpr[4] == 60);
    assert(cpu.pc == 0);
}

static void testLWZURejectsZeroBase() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZU(3, 0, 16)
    );

    assert(result == CpuStepResult::UnsupportedInstruction);
    assert(cpu.pc == 0);
}

static void testLWZURejectsSameRegisters() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 32;

    const auto result = interpreter.execute(
        cpu, memory, encodeLWZU(3, 3, 8)
    );

    assert(result == CpuStepResult::UnsupportedInstruction);
    assert(cpu.gpr[3] == 32);
    assert(cpu.pc == 0);
}

int main() {
    testLWZUPositive();
    testLWZUNegativeDisplacement();
    testLWZUZeroExtension();
    testLWZUMemoryError();
    testLWZURejectsZeroBase();
    testLWZURejectsSameRegisters();

    std::cout << "All LWZU runtime tests passed!\n";

    return 0;
}
