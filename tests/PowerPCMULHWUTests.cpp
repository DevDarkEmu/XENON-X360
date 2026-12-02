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

uint32_t makeMULHWU(
    uint32_t rt,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (rt << 21) |
        (ra << 16) |
        (rb << 11) |
        (11u << 1) |
        (record ? 1u : 0u);
}

bool testPositiveMultiplication() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = 100;
    cpu.gpr[4] = 200;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHWU(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0);
    CHECK(cpu.pc == 4);

    return true;
}

bool testHighResult() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = 0x80000000u;
    cpu.gpr[4] = 4u;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHWU(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 2u);

    return true;
}

bool testMaximumUnsignedValues() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = 0xFFFFFFFFu;
    cpu.gpr[4] = 0xFFFFFFFFu;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHWU(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0xFFFFFFFEu);

    return true;
}

bool testMultiplicationByZero() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = 123456u;
    cpu.gpr[4] = 0u;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHWU(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0u);

    return true;
}

bool testRecordPositiveResult() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = 0x80000000u;
    cpu.gpr[4] = 4u;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHWU(5, 3, 4, true)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 2u);
    CHECK((cpu.cr >> 28) == 0x4u);

    return true;
}

bool testRecordZeroResult() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = 123456u;
    cpu.gpr[4] = 0u;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHWU(5, 3, 4, true)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0u);
    CHECK((cpu.cr >> 28) == 0x2u);

    return true;
}

int main() {

    if (!testPositiveMultiplication()) {
        return 1;
    }

    if (!testHighResult()) {
        return 1;
    }

    if (!testMaximumUnsignedValues()) {
        return 1;
    }

    if (!testMultiplicationByZero()) {
        return 1;
    }

    if (!testRecordPositiveResult()) {
        return 1;
    }

    if (!testRecordZeroResult()) {
        return 1;
    }

    std::cout << "MULHWU Execution Tests PASSED\n";

    return 0;
}
