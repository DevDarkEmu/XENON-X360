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

static uint32_t makeCMPLI(
    uint32_t bf,
    uint32_t ra,
    uint16_t immediate
) {
    return (10u << 26)
        | (bf << 23)
        | (ra << 16)
        | immediate;
}

static uint32_t getCRField(
    const Xenon::CpuState& cpu,
    uint32_t bf
) {
    return (cpu.cr >> (28u - bf * 4u)) & 0xFu;
}

bool testCMPLILessThan() {
    Xenon::CpuState cpu;
    cpu.reset();

    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[3] = 10;
    cpu.pc = 0x1000;

    const uint32_t instruction =
        makeCMPLI(0, 3, 20);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu, 0) == 0x8);
    CHECK(cpu.pc == 0x1004);

    return true;
}

bool testCMPLIGreaterThan() {
    Xenon::CpuState cpu;
    cpu.reset();

    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[3] = 30;

    const uint32_t instruction =
        makeCMPLI(0, 3, 20);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu, 0) == 0x4);

    return true;
}

bool testCMPLIEqual() {
    Xenon::CpuState cpu;
    cpu.reset();

    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[3] = 20;

    const uint32_t instruction =
        makeCMPLI(0, 3, 20);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu, 0) == 0x2);

    return true;
}

bool testCMPLIPreservesOtherCRFields() {
    Xenon::CpuState cpu;
    cpu.reset();

    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[3] = 10;
    cpu.cr = 0x12345678;

    const uint32_t instruction =
        makeCMPLI(2, 3, 20);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu, 2) == 0x8);

    CHECK((cpu.cr & 0xF0000000u) == 0x10000000u);
    CHECK((cpu.cr & 0x000FFFFFu) == 0x00045678u);

    return true;
}

bool testCMPLIUnsignedImmediateFFFF() {
    Xenon::CpuState cpu;
    cpu.reset();

    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[3] = 65535;

    const uint32_t instruction =
        makeCMPLI(0, 3, 0xFFFF);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu, 0) == 0x2);

    return true;
}

bool testCMPLIWithSOBit() {
    Xenon::CpuState cpu;
    cpu.reset();

    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[3] = 10;
    cpu.xer = 0x80000000u;

    const uint32_t instruction =
        makeCMPLI(0, 3, 20);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(getCRField(cpu, 0) == 0x9);

    return true;
}

int main() {
    int passed = 0;
    int total = 6;

    if (testCMPLILessThan()) {
        std::cout << "[PASS] CMPLI Less Than\n";
        passed++;
    }

    if (testCMPLIGreaterThan()) {
        std::cout << "[PASS] CMPLI Greater Than\n";
        passed++;
    }

    if (testCMPLIEqual()) {
        std::cout << "[PASS] CMPLI Equal\n";
        passed++;
    }

    if (testCMPLIPreservesOtherCRFields()) {
        std::cout << "[PASS] CMPLI Preserves Other CR Fields\n";
        passed++;
    }

    if (testCMPLIUnsignedImmediateFFFF()) {
        std::cout << "[PASS] CMPLI Unsigned Immediate 0xFFFF\n";
        passed++;
    }

    if (testCMPLIWithSOBit()) {
        std::cout << "[PASS] CMPLI SO Bit\n";
        passed++;
    }

    std::cout << "\nCMPLI Tests: "
              << passed << "/" << total
              << " passed\n";

    return passed == total ? 0 : 1;
}
