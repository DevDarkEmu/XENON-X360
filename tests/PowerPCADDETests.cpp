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

namespace {

constexpr uint32_t CARRY_BIT = 1u << 29;
constexpr uint32_t SO_BIT = 1u << 31;

// ADDE: opcode 31, XO 138.
uint32_t makeADDE(
    uint32_t rt,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return (31u << 26) |
           (rt << 21) |
           (ra << 16) |
           (rb << 11) |
           (138u << 1) |
           (record ? 1u : 0u);
}

bool testADDEBasicSum() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.xer = 0;
    cpu.pc = 0x1000;

    const uint32_t instruction =
        makeADDE(3, 4, 5);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);
    CHECK((cpu.xer & CARRY_BIT) == 0);
    CHECK(cpu.pc == 0x1004);

    return true;
}

bool testADDECarryIn() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.xer = CARRY_BIT;
    cpu.pc = 0x2000;

    const uint32_t instruction =
        makeADDE(3, 4, 5);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 31);
    CHECK((cpu.xer & CARRY_BIT) == 0);
    CHECK(cpu.pc == 0x2004);

    return true;
}

bool testADDECarryOutFromOperands() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[5] = 1;
    cpu.xer = 0;
    cpu.pc = 0x3000;

    const uint32_t instruction =
        makeADDE(3, 4, 5);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK((cpu.xer & CARRY_BIT) != 0);
    CHECK(cpu.pc == 0x3004);

    return true;
}

bool testADDECarryOutFromCarryIn() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[5] = 0;
    cpu.xer = CARRY_BIT;
    cpu.pc = 0x4000;

    const uint32_t instruction =
        makeADDE(3, 4, 5);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK((cpu.xer & CARRY_BIT) != 0);
    CHECK(cpu.pc == 0x4004);

    return true;
}

bool testADDEClearsCarryAndPreservesSO() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 7;

    cpu.xer =
        CARRY_BIT |
        SO_BIT |
        0x1234u;

    const uint32_t instruction =
        makeADDE(3, 4, 5);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 13);
    CHECK((cpu.xer & CARRY_BIT) == 0);
    CHECK((cpu.xer & SO_BIT) != 0);
    CHECK((cpu.xer & 0x1234u) == 0x1234u);

    return true;
}

bool testADDERecordPositive() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.xer = 0;
    cpu.cr = 0x01234567;
    cpu.pc = 0x5000;

    const uint32_t instruction =
        makeADDE(3, 4, 5, true);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);
    CHECK(((cpu.cr >> 28) & 0xFu) == 0x4);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0x5004);

    return true;
}

bool testADDERecordZero() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.gpr[5] = 0;
    cpu.xer = 0;
    cpu.cr = 0x01234567;

    const uint32_t instruction =
        makeADDE(3, 4, 5, true);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(((cpu.cr >> 28) & 0xFu) == 0x2);

    return true;
}

bool testADDERecordNegative() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[5] = 0;
    cpu.xer = 0;
    cpu.cr = 0x01234567;

    const uint32_t instruction =
        makeADDE(3, 4, 5, true);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
    CHECK(((cpu.cr >> 28) & 0xFu) == 0x8);

    return true;
}

} // namespace

int main() {

    if (!testADDEBasicSum()) return 1;
    if (!testADDECarryIn()) return 1;
    if (!testADDECarryOutFromOperands()) return 1;
    if (!testADDECarryOutFromCarryIn()) return 1;
    if (!testADDEClearsCarryAndPreservesSO()) return 1;
    if (!testADDERecordPositive()) return 1;
    if (!testADDERecordZero()) return 1;
    if (!testADDERecordNegative()) return 1;

    std::cout << "All ADDE runtime tests passed!\n";

    return 0;
}
