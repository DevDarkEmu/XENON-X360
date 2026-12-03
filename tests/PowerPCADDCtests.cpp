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

uint32_t makeADDC(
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
        (10u << 1) |
        (record ? 1u : 0u);
}

bool testADDCBasic() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 100;
    cpu.gpr[5] = 50;
    cpu.pc = 0x1000;

    const auto result =
        interpreter.execute(cpu, makeADDC(3, 4, 5));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 150);
    CHECK((cpu.xer & CARRY_BIT) == 0);
    CHECK(cpu.pc == 0x1004);

    return true;
}

bool testADDCWithCarryOut() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[5] = 1;
    cpu.pc = 0x2000;

    const auto result =
        interpreter.execute(cpu, makeADDC(3, 4, 5));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK((cpu.xer & CARRY_BIT) != 0);
    CHECK(cpu.pc == 0x2004);

    return true;
}

bool testADDCClearsPreviousCarry() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.xer = CARRY_BIT | (1u << 31);
    cpu.pc = 0x3000;

    const auto result =
        interpreter.execute(cpu, makeADDC(3, 4, 5));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);
    CHECK((cpu.xer & CARRY_BIT) == 0);
    CHECK((cpu.xer & (1u << 31)) != 0);
    CHECK(cpu.pc == 0x3004);

    return true;
}

bool testADDCRecord() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.cr = 0x01234567;
    cpu.pc = 0x4000;

    const auto result =
        interpreter.execute(cpu, makeADDC(3, 4, 5, true));

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x4);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0x4004);

    return true;
}

} // namespace

int main() {

    int passed = 0;
    int failed = 0;

    if (testADDCBasic()) {
        std::cout << "[PASS] ADDC Basic\n";
        passed++;
    } else {
        std::cout << "[FAIL] ADDC Basic\n";
        failed++;
    }

    if (testADDCWithCarryOut()) {
        std::cout << "[PASS] ADDC Carry Out\n";
        passed++;
    } else {
        std::cout << "[FAIL] ADDC Carry Out\n";
        failed++;
    }

    if (testADDCClearsPreviousCarry()) {
        std::cout << "[PASS] ADDC Clears Previous Carry\n";
        passed++;
    } else {
        std::cout << "[FAIL] ADDC Clears Previous Carry\n";
        failed++;
    }

    if (testADDCRecord()) {
        std::cout << "[PASS] ADDC Record\n";
        passed++;
    } else {
        std::cout << "[FAIL] ADDC Record\n";
        failed++;
    }

    std::cout << "\nADDC Runtime Tests: "
              << passed << " passed, "
              << failed << " failed\n";

    return failed == 0 ? 0 : 1;
}
