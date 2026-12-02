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

// CMPI: resultado menor que (LT).
bool testCMPI_LessThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[3] = 0xFFFFFFFFu;

    uint32_t instruction =
        (11u << 26) |
        (3u << 16) |
        1u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x8);
    CHECK(cpu.pc == 4);

    return true;
}

// CMPI: resultado maior que (GT).
bool testCMPI_GreaterThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[3] = 5;

    uint32_t instruction =
        (11u << 26) |
        (3u << 16) |
        0xFFFEu;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x4);

    return true;
}

// CMPI: resultado igual (EQ).
bool testCMPI_Equal() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[3] = 0xFFFFFFFEu;

    uint32_t instruction =
        (11u << 26) |
        (3u << 16) |
        0xFFFEu;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x2);

    return true;
}

// CMPL: comparação sem sinal, maior que.
bool testCMPL_UnsignedGreaterThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[3] = 0xFFFFFFFFu;
    cpu.gpr[4] = 1;

    uint32_t instruction =
        (31u << 26) |
        (3u << 16) |
        (4u << 11) |
        (32u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x4);

    return true;
}

// CMPL: comparação sem sinal, menor que.
bool testCMPL_UnsignedLessThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[3] = 1;
    cpu.gpr[4] = 0xFFFFFFFFu;

    uint32_t instruction =
        (31u << 26) |
        (3u << 16) |
        (4u << 11) |
        (32u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x8);

    return true;
}

// Verifica a atualização de outro campo do CR.
bool testComparePreservesOtherCrFields() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.cr = 0x12345678u;
    cpu.gpr[4] = 7;

    uint32_t instruction =
        (11u << 26) |
        (2u << 23) |
        (4u << 16) |
        7u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.cr == 0x12245678u);

    return true;
}

// Verifica o bit SO proveniente do XER.
bool testCompareOverflowSummaryBit() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 10;
    cpu.xer = 0x80000000u;

    uint32_t instruction =
        (11u << 26) |
        (3u << 16) |
        10u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x3);

    return true;
}

// CMPI de 64 bits: comparação com sinal.
bool testCMPI64GreaterThan() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 0x0000000100000000ULL;

    uint32_t instruction =
        (11u << 26) |
        (1u << 21) |
        (3u << 16) |
        5u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x4);
    CHECK(cpu.pc == 4);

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

    runTest("CMPI Less Than", testCMPI_LessThan);
    runTest("CMPI Greater Than", testCMPI_GreaterThan);
    runTest("CMPI Equal", testCMPI_Equal);
    runTest("CMPL Unsigned Greater", testCMPL_UnsignedGreaterThan);
    runTest("CMPL Unsigned Less", testCMPL_UnsignedLessThan);
    runTest("Compare Preserves CR Fields",
            testComparePreservesOtherCrFields);
    runTest("Compare SO Bit", testCompareOverflowSummaryBit);
    runTest("CMPI 64-bit Greater Than", testCMPI64GreaterThan);

    std::cout << "\n============================\n";
    std::cout << "Compare Tests: "
              << passed << " passed, "
              << failed << " failed\n";
    std::cout << "============================\n";

    return failed == 0 ? 0 : 1;
}
