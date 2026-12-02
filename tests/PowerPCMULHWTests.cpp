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

uint32_t makeMULHW(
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
        (75u << 1) |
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
        makeMULHW(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0);
    CHECK(cpu.pc == 4);

    return true;
}

bool testNegativeMultiplication() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = static_cast<uint32_t>(-2);
    cpu.gpr[4] = 3;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHW(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(
        static_cast<uint32_t>(cpu.gpr[5]) ==
        0xFFFFFFFFu
    );

    return true;
}

bool testNonZeroHighResult() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = 0x40000000u;
    cpu.gpr[4] = 4u;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHW(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 1u);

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
        makeMULHW(5, 3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 0u);

    return true;
}

bool testRecordPositiveResult() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = 0x40000000u;
    cpu.gpr[4] = 4u;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHW(5, 3, 4, true)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 1u);
    CHECK((cpu.cr >> 28) == 0x4u);

    return true;
}

bool testRecordNegativeResult() {

    Xenon::CpuState cpu;
    cpu.reset();

    cpu.gpr[3] = static_cast<uint32_t>(-2);
    cpu.gpr[4] = 3u;

    Xenon::PowerPCInterpreter interpreter;

    const auto result = interpreter.execute(
        cpu,
        makeMULHW(5, 3, 4, true)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(
        static_cast<uint32_t>(cpu.gpr[5]) ==
        0xFFFFFFFFu
    );
    CHECK((cpu.cr >> 28) == 0x8u);

    return true;
}

int main() {

    if (!testPositiveMultiplication()) {
        return 1;
    }

    if (!testNegativeMultiplication()) {
        return 1;
    }

    if (!testNonZeroHighResult()) {
        return 1;
    }

    if (!testMultiplicationByZero()) {
        return 1;
    }

    if (!testRecordPositiveResult()) {
        return 1;
    }

    if (!testRecordNegativeResult()) {
        return 1;
    }

    std::cout << "MULHW Execution Tests PASSED\n";

    return 0;
}
