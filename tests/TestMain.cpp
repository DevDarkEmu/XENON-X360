#include <cstdint>
#include <iostream>

#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "Memory.h"

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "TEST FAILED: " << #condition \
                      << " (line " << __LINE__ << ")\n"; \
            return false; \
        } \
    } while (0)

bool testCpuReset() {
    Xenon::CpuState cpu;

    cpu.gpr[1] = 100;
    cpu.pc = 0x1000;
    cpu.lr = 20;

    cpu.reset();

    CHECK(cpu.gpr[1] == 0);
    CHECK(cpu.pc == 0);
    CHECK(cpu.lr == 0);

    return true;
}

bool testAddi() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;

    uint32_t instruction =
        (14u << 26) | (3u << 21) | 42u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 42);
    CHECK(cpu.pc == 0x1004);

    return true;
}

bool testAddiNegative() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 100;
    cpu.pc = 0x2000;

    uint32_t instruction =
        (14u << 26) |
        (5u << 21) |
        (4u << 16) |
        static_cast<uint16_t>(-5);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 95);
    CHECK(cpu.pc == 0x2004);

    return true;
}

bool testOri() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0xF000;
    cpu.pc = 0x3000;

    uint32_t instruction =
        (24u << 26) |
        (5u << 21) |
        (6u << 16) |
        0x00F0u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0xF0F0);
    CHECK(cpu.pc == 0x3004);

    return true;
}

bool testMemory() {
    Xenon::Memory memory(16);

    CHECK(memory.size() == 16);

    CHECK(memory.write8(0, 0xAB));
    CHECK(memory.write16(2, 0x1234));
    CHECK(memory.write32(4, 0x89ABCDEF));

    uint8_t value8 = 0;
    uint16_t value16 = 0;
    uint32_t value32 = 0;

    CHECK(memory.read8(0, value8));
    CHECK(memory.read16(2, value16));
    CHECK(memory.read32(4, value32));

    CHECK(value8 == 0xAB);
    CHECK(value16 == 0x1234);
    CHECK(value32 == 0x89ABCDEF);

    CHECK(!memory.write32(14, 0x12345678));
    CHECK(!memory.read32(14, value32));

    return true;
}

bool testLwz() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    CHECK(memory.write32(8, 0x12345678));

    cpu.pc = 0x4000;
    cpu.gpr[5] = 4;

    // LWZ r6, 4(r5)
    uint32_t instruction =
        (32u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0x12345678);
    CHECK(cpu.pc == 0x4004);

    return true;
}

bool testStw() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    cpu.pc = 0x5000;
    cpu.gpr[3] = 0x89ABCDEF;
    cpu.gpr[5] = 8;

    // STW r3, 4(r5)
    uint32_t instruction =
        (36u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);

    uint32_t stored = 0;
    CHECK(memory.read32(12, stored));
    CHECK(stored == 0x89ABCDEF);
    CHECK(cpu.pc == 0x5004);

    return true;
}

bool testMemoryAccessError() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(16);

    cpu.pc = 0x6000;
    cpu.gpr[3] = 0x12345678;

    // STW r3, 14(r0): acesso fora dos limites
    uint32_t instruction =
        (36u << 26) |
        (3u << 21) |
        14u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.pc == 0x6000);

    return true;
}

int main() {
    int passed = 0;

    if (testCpuReset()) {
        std::cout << "[PASS] CPU Reset\n";
        passed++;
    } else return 1;

    if (testAddi()) {
        std::cout << "[PASS] PowerPC ADDI\n";
        passed++;
    } else return 1;

    if (testAddiNegative()) {
        std::cout << "[PASS] PowerPC ADDI Negative\n";
        passed++;
    } else return 1;

    if (testOri()) {
        std::cout << "[PASS] PowerPC ORI\n";
        passed++;
    } else return 1;

    if (testMemory()) {
        std::cout << "[PASS] Memory\n";
        passed++;
    } else return 1;

    if (testLwz()) {
        std::cout << "[PASS] PowerPC LWZ\n";
        passed++;
    } else return 1;

    if (testStw()) {
        std::cout << "[PASS] PowerPC STW\n";
        passed++;
    } else return 1;

    if (testMemoryAccessError()) {
        std::cout << "[PASS] Memory Access Error\n";
        passed++;
    } else return 1;

    std::cout << "\nAll " << passed
              << " tests passed successfully!\n";

    return 0;
}
