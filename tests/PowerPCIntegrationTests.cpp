
#include <cstdint>
#include <iostream>

#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"
#include "Memory.h"

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "TEST FAILED: " << #condition \
                      << " (line " << __LINE__ << ")\n"; \
            return false; \
        } \
    } while (0)

bool testADDIIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    const uint32_t instruction =
        (14u << 26) | (3u << 21) | 5u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 5);

    return true;
}

bool testADDIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);

    return true;
}

bool testLWZIntegration() {
    Xenon::CpuState cpu;
    Xenon::Memory memory(0x1000);
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    CHECK(memory.write32(0x100, 0x12345678));

    cpu.gpr[4] = 0x100;

    const uint32_t instruction =
        (32u << 26) |
        (3u << 21) |
        (4u << 16);

    auto result = interpreter.execute(
        cpu,
        memory,
        instruction
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0x12345678);

    return true;
}

bool testSTWIntegration() {
    Xenon::CpuState cpu;
    Xenon::Memory memory(0x1000);
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 0xABCDEF12;
    cpu.gpr[4] = 0x100;

    const uint32_t instruction =
        (36u << 26) |
        (3u << 21) |
        (4u << 16);

    auto result = interpreter.execute(
        cpu,
        memory,
        instruction
    );

    CHECK(result == Xenon::CpuStepResult::Executed);

    uint32_t value = 0;

    CHECK(memory.read32(0x100, value));
    CHECK(value == 0xABCDEF12);

    return true;
}

bool testUnknownInstructionIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    const uint32_t instruction = 0xFFFFFFFF;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(
        result ==
        Xenon::CpuStepResult::UnsupportedInstruction
    );

    return true;
}

int main() {
    int passed = 0;
    int failed = 0;

    auto runTest = [&](const char* name, bool (*test)()) {
        std::cout << "Running " << name << "... ";

        if (test()) {
            std::cout << "PASSED\n";
            passed++;
        } else {
            std::cout << "FAILED\n";
            failed++;
        }
    };

    runTest("ADDI Integration", testADDIIntegration);
    runTest("ADD Integration", testADDIntegration);
    runTest("LWZ Integration", testLWZIntegration);
    runTest("STW Integration", testSTWIntegration);

    runTest(
        "Unknown Instruction Integration",
        testUnknownInstructionIntegration
    );

    std::cout << "\n========== INTEGRATION TEST RESULTS ==========\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}
