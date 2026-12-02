#include <cstdint>
#include <iostream>

#include "CpuState.h"
#include "PowerPCInterpreter.h"

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "TEST FAILED: " << #condition \
                      << " (line " << __LINE__ << ")\n"; \
            return false; \
        } \
    } while (0)

static uint32_t getCRField(
    const Xenon::CpuState& cpu,
    uint32_t bf = 0
) {
    return (cpu.cr >> (28u - bf * 4u)) & 0xFu;
}

// CMPLI de 64 bits: comparação unsigned, maior que.
bool testCMPLI64GreaterThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[3] = 0x0000000100000000ULL;

    const uint32_t instruction =
        (10u << 26) |
        (1u << 21) |
        (3u << 16) |
        5u;

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu) == 0x4);
    CHECK(cpu.pc == 4);

    return true;
}

// CMPLI de 64 bits: comparação unsigned, menor que.
bool testCMPLI64LessThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[3] = 3;

    const uint32_t instruction =
        (10u << 26) |
        (1u << 21) |
        (3u << 16) |
        5u;

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu) == 0x8);

    return true;
}

// CMP de 64 bits: comparação signed, menor que.
bool testCMP64LessThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[4] = 1;

    const uint32_t instruction =
        (31u << 26) |
        (1u << 21) |
        (3u << 16) |
        (4u << 11);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu) == 0x8);

    return true;
}

// CMP de 64 bits: comparação signed, maior que.
bool testCMP64GreaterThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 10;
    cpu.gpr[4] = 5;

    const uint32_t instruction =
        (31u << 26) |
        (1u << 21) |
        (3u << 16) |
        (4u << 11);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu) == 0x4);

    return true;
}

// CMPL de 64 bits: comparação unsigned, maior que.
bool testCMPL64GreaterThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 0x0000000100000000ULL;
    cpu.gpr[4] = 1;

    const uint32_t instruction =
        (31u << 26) |
        (1u << 21) |
        (3u << 16) |
        (4u << 11) |
        (32u << 1);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu) == 0x4);

    return true;
}

// CMPL de 64 bits: comparação unsigned, menor que.
bool testCMPL64LessThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 1;
    cpu.gpr[4] = 0x0000000100000000ULL;

    const uint32_t instruction =
        (31u << 26) |
        (1u << 21) |
        (3u << 16) |
        (4u << 11) |
        (32u << 1);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu) == 0x8);

    return true;
}

int main() {
    int passed = 0;
    int failed = 0;

    const auto runTest =
        [&passed, &failed](const char* name, bool (*test)()) {

            std::cout << "Running: " << name << "\n";

            if (test()) {
                std::cout << "PASSED: " << name << "\n";
                passed++;
            }
            else {
                std::cout << "FAILED: " << name << "\n";
                failed++;
            }
        };

    runTest("CMPLI 64-bit Greater Than",
            testCMPLI64GreaterThan);

    runTest("CMPLI 64-bit Less Than",
            testCMPLI64LessThan);

    runTest("CMP 64-bit Less Than",
            testCMP64LessThan);

    runTest("CMP 64-bit Greater Than",
            testCMP64GreaterThan);

    runTest("CMPL 64-bit Greater Than",
            testCMPL64GreaterThan);

    runTest("CMPL 64-bit Less Than",
            testCMPL64LessThan);

    std::cout << "\n============================\n";
    std::cout << "64-bit Compare Tests: "
              << passed << " passed, "
              << failed << " failed\n";
    std::cout << "============================\n";

    return failed == 0 ? 0 : 1;
}
