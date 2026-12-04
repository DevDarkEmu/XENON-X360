#include <cstdint>
#include <iostream>
#include <limits>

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

uint32_t makeSUBFC(
    uint32_t rt,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return (31u << 26) |
           (rt << 21) |
           (ra << 16) |
           (rb << 11) |
           (8u << 1) |
           (record ? 1u : 0u);
}

bool testSUBFCWithoutBorrow() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;
    cpu.pc = 0x1000;

    const auto result =
        interpreter.execute(cpu, makeSUBFC(3, 4, 5));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 15);
    CHECK(((cpu.xer >> 29) & 1u) == 1u);
    CHECK(cpu.pc == 0x1004);

    return true;
}

bool testSUBFCWithBorrow() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 20;
    cpu.gpr[5] = 5;

    const auto result =
        interpreter.execute(cpu, makeSUBFC(3, 4, 5));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] ==
          std::numeric_limits<uint64_t>::max() - 14);
    CHECK(((cpu.xer >> 29) & 1u) == 0u);

    return true;
}

bool testSUBFCEqualOperands() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 100;
    cpu.gpr[5] = 100;

    const auto result =
        interpreter.execute(cpu, makeSUBFC(3, 4, 5));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(((cpu.xer >> 29) & 1u) == 1u);

    return true;
}

bool testSUBFCPreserveXER() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;

    cpu.xer = 0xA0000000u;

    const auto result =
        interpreter.execute(cpu, makeSUBFC(3, 4, 5));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 15);
    CHECK(((cpu.xer >> 29) & 1u) == 1u);
    CHECK((cpu.xer & ~(1u << 29)) ==
          (0xA0000000u & ~(1u << 29)));

    return true;
}

bool testSUBFCCR0Positive() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;
    cpu.cr = 0x01234567;

    const auto result =
        interpreter.execute(cpu, makeSUBFC(3, 4, 5, true));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 15);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x4);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567u);

    return true;
}

bool testSUBFCCR0Zero() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 100;
    cpu.gpr[5] = 100;

    const auto result =
        interpreter.execute(cpu, makeSUBFC(3, 4, 5, true));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x2);

    return true;
}

bool testSUBFCCR0Negative() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 20;
    cpu.gpr[5] = 5;

    const auto result =
        interpreter.execute(cpu, makeSUBFC(3, 4, 5, true));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] ==
          std::numeric_limits<uint64_t>::max() - 14);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x8);

    return true;
}

bool testSUBFCWithoutRecordPreservesCR() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;
    cpu.cr = 0x12345678;

    const auto result =
        interpreter.execute(cpu, makeSUBFC(3, 4, 5, false));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.cr == 0x12345678);

    return true;
}

int main() {
    int passed = 0;

    if (testSUBFCWithoutBorrow()) {
        ++passed;
        std::cout << "[PASS] SUBFC Without Borrow\n";
    }

    if (testSUBFCWithBorrow()) {
        ++passed;
        std::cout << "[PASS] SUBFC With Borrow\n";
    }

    if (testSUBFCEqualOperands()) {
        ++passed;
        std::cout << "[PASS] SUBFC Equal Operands\n";
    }

    if (testSUBFCPreserveXER()) {
        ++passed;
        std::cout << "[PASS] SUBFC Preserve XER\n";
    }

    if (testSUBFCCR0Positive()) {
        ++passed;
        std::cout << "[PASS] SUBFC CR0 Positive\n";
    }

    if (testSUBFCCR0Zero()) {
        ++passed;
        std::cout << "[PASS] SUBFC CR0 Zero\n";
    }

    if (testSUBFCCR0Negative()) {
        ++passed;
        std::cout << "[PASS] SUBFC CR0 Negative\n";
    }

    if (testSUBFCWithoutRecordPreservesCR()) {
        ++passed;
        std::cout << "[PASS] SUBFC Without Record\n";
    }

    std::cout << "\nSUBFC Tests: "
              << passed << "/8 passed\n";

    return passed == 8 ? 0 : 1;
}
