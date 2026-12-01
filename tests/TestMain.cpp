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
    } while (false)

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

    // ADDI r3, r0, 42
    uint32_t instruction =
        (14u << 26) |
        (3u << 21) |
        42u;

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

    // ADDI r5, r4, -5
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

    // ORI r6, r5, 0x00F0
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

    // Teste de limites da memória
    CHECK(!memory.write32(14, 0x12345678));
    CHECK(!memory.read32(14, value32));

    return true;
}

int main() {
    int passed = 0;

    if (testCpuReset()) {
        std::cout << "[PASS] CPU Reset\n";
        passed++;
    } else {
        return 1;
    }

    if (testAddi()) {
        std::cout << "[PASS] PowerPC ADDI\n";
        passed++;
    } else {
        return 1;
    }

    if (testAddiNegative()) {
        std::cout << "[PASS] PowerPC ADDI Negative\n";
        passed++;
    } else {
        return 1;
    }

    if (testOri()) {
        std::cout << "[PASS] PowerPC ORI\n";
        passed++;
    } else {
        return 1;
    }

    if (testMemory()) {
        std::cout << "[PASS] Memory\n";
        passed++;
    } else {
        return 1;
    }

    std::cout << "\nAll " << passed
              << " tests passed successfully!\n";

    return 0;
}
