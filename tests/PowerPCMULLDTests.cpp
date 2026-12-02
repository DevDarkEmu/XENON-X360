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

static uint32_t makeMULLD(
    uint32_t rt,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return (31u << 26) |
           (rt << 21) |
           (ra << 16) |
           (rb << 11) |
           (233u << 1) |
           (record ? 1u : 0u);
}

bool testMULLDPositive() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 10;
    cpu.gpr[4] = 5;

    const auto result = interpreter.execute(
        cpu, makeMULLD(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 50);
    CHECK(cpu.pc == 4);

    return true;
}

bool testMULLD64Bit() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 0x0000000100000000ULL;
    cpu.gpr[4] = 2;

    const auto result = interpreter.execute(
        cpu, makeMULLD(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0x0000000200000000ULL);

    return true;
}

bool testMULLDNegative() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = static_cast<uint64_t>(-10LL);
    cpu.gpr[4] = 5;

    const auto result = interpreter.execute(
        cpu, makeMULLD(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == static_cast<uint64_t>(-50LL));

    return true;
}

bool testMULLDOverflow() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[4] = 2;

    const auto result = interpreter.execute(
        cpu, makeMULLD(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0xFFFFFFFFFFFFFFFEULL);

    return true;
}

bool testMULLDRecord() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    cpu.gpr[3] = 0;
    cpu.gpr[4] = 10;

    const auto result = interpreter.execute(
        cpu, makeMULLD(5, 3, 4, true)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0);
    CHECK((cpu.cr >> 28 & 0xFu) == 0x2);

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

    runTest("MULLD Positive", testMULLDPositive);
    runTest("MULLD 64-bit", testMULLD64Bit);
    runTest("MULLD Negative", testMULLDNegative);
    runTest("MULLD Overflow", testMULLDOverflow);
    runTest("MULLD Record", testMULLDRecord);

    std::cout << "\nMULLD Tests: "
              << passed << " passed, "
              << failed << " failed\n";

    return failed == 0 ? 0 : 1;
}
