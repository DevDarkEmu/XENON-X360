#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"
#include "Memory.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeLBZ(
    uint8_t destination,
    uint8_t base,
    int16_t displacement
) {
    return (34u << 26) |
           (static_cast<uint32_t>(destination) << 21) |
           (static_cast<uint32_t>(base) << 16) |
           static_cast<uint16_t>(displacement);
}

static void testLBZPositive() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 32;
    memory.write8(40, 0xAB);

    const auto result = interpreter.execute(
        cpu, memory, encodeLBZ(3, 4, 8)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xAB);
    assert(cpu.pc == 4);
}

static void testLBZNegativeDisplacement() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 64;
    memory.write8(60, 0xCD);

    const auto result = interpreter.execute(
        cpu, memory, encodeLBZ(3, 4, -4)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xCD);
    assert(cpu.pc == 4);
}

static void testLBZZeroBase() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    memory.write8(16, 0xEF);

    const auto result = interpreter.execute(
        cpu, memory, encodeLBZ(3, 0, 16)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0xEF);
    assert(cpu.pc == 4);
}

static void testLBZZeroExtension() {
    CpuState cpu;
    Memory memory(256);
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 32;
    memory.write8(32, 0xFF);

    const auto result = interpreter.execute(
        cpu, memory, encodeLBZ(3, 4, 0)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x00000000000000FFULL);
}

static void testLBZMemoryError() {
    CpuState cpu;
    Memory memory(64);
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x1234;
    cpu.gpr[4] = 60;

    const auto result = interpreter.execute(
        cpu, memory, encodeLBZ(3, 4, 8)
    );

    assert(result == CpuStepResult::MemoryAccessError);
    assert(cpu.gpr[3] == 0x1234);
    assert(cpu.pc == 0);
}

int main() {
    testLBZPositive();
    testLBZNegativeDisplacement();
    testLBZZeroBase();
    testLBZZeroExtension();
    testLBZMemoryError();

    std::cout << "All LBZ runtime tests passed!\n";

    return 0;
}
