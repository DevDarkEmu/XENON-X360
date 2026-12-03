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

// ============================================================
// ADD RUNTIME TESTS
// ============================================================

bool testAddBasic() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.pc = 0x1000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1);

    const auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);
    CHECK(cpu.pc == 0x1004);

    return true;
}

bool testAdd64Bit() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0x100000000ULL;
    cpu.gpr[5] = 0x200000000ULL;
    cpu.pc = 0x2000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1);

    const auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0x300000000ULL);
    CHECK(cpu.pc == 0x2004);

    return true;
}

bool testAddOverflowWraparound() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[5] = 1;
    cpu.pc = 0x3000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1);

    const auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(cpu.pc == 0x3004);

    return true;
}

bool testAddRecordPositive() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.cr = 0x01234567;
    cpu.pc = 0x4000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1) |
        1u;

    const auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x4);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0x4004);

    return true;
}

bool testAddRecordZero() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = static_cast<uint64_t>(-10LL);
    cpu.cr = 0x01234567;
    cpu.pc = 0x5000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1) |
        1u;

    const auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x2);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0x5004);

    return true;
}

bool testAddRecordNegative() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[5] = 0;
    cpu.cr = 0x01234567;
    cpu.pc = 0x6000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1) |
        1u;

    const auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x8);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0x6004);

    return true;
}

int main() {
    int passed = 0;
    int failed = 0;

    const auto run = [&](const char* name, bool (*test)()) {
        if (test()) {
            std::cout << "[PASS] " << name << '\n';
            ++passed;
        } else {
            std::cout << "[FAIL] " << name << '\n';
            ++failed;
        }
    };

    run("ADD Basic", testAddBasic);
    run("ADD 64-bit", testAdd64Bit);
    run("ADD Overflow Wraparound", testAddOverflowWraparound);
    run("ADD Record Positive", testAddRecordPositive);
    run("ADD Record Zero", testAddRecordZero);
    run("ADD Record Negative", testAddRecordNegative);

    std::cout << "\nPassed: " << passed
              << " | Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
