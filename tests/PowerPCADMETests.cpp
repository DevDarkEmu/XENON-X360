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

constexpr uint32_t CARRY_BIT = 1u << 29;
constexpr uint32_t SO_BIT = 1u << 31;

uint32_t makeADDMEInstruction(
    uint32_t rt,
    uint32_t ra,
    bool record = false
) {
    return (31u << 26) |
           (rt << 21) |
           (ra << 16) |
           (234u << 1) |
           (record ? 1u : 0u);
}

// CA = 0: resultado RA - 1.
bool testADDMEWithoutCarry() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = 0;
    cpu.pc = 0x1000;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 9);
    CHECK((cpu.xer & CARRY_BIT) != 0);
    CHECK(cpu.pc == 0x1004);

    return true;
}

// CA = 1: resultado RA.
bool testADDMEWithCarry() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = CARRY_BIT;
    cpu.pc = 0x2000;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 10);
    CHECK((cpu.xer & CARRY_BIT) != 0);
    CHECK(cpu.pc == 0x2004);

    return true;
}

// RA = 0 e CA = 0: resultado UINT64_MAX, sem carry.
bool testADMEZeroWithoutCarry() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.xer = 0;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] ==
          std::numeric_limits<uint64_t>::max());
    CHECK((cpu.xer & CARRY_BIT) == 0);

    return true;
}

// RA = 0 e CA = 1: resultado zero, com carry.
bool testADMEZeroWithCarry() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.xer = CARRY_BIT;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK((cpu.xer & CARRY_BIT) != 0);

    return true;
}

// Verifica preservação dos outros bits do XER.
bool testADDMEPreservesXER() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    const uint32_t otherBits =
        SO_BIT | (1u << 25) | (1u << 20);

    cpu.gpr[4] = 10;
    cpu.xer = otherBits;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 9);
    CHECK((cpu.xer & ~CARRY_BIT) == otherBits);
    CHECK((cpu.xer & CARRY_BIT) != 0);

    return true;
}

// CR0 positivo.
bool testADDMECR0Positive() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = 0;
    cpu.cr = 0x01234567;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4, true)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 9);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x4);
    CHECK((cpu.cr & 0x0FFFFFFF) == 0x01234567);

    return true;
}

// CR0 zero.
bool testADDMECR0Zero() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.xer = CARRY_BIT;
    cpu.cr = 0x01234567;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4, true)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x2);
    CHECK((cpu.cr & 0x0FFFFFFF) == 0x01234567);

    return true;
}

// CR0 negativo.
bool testADDMECR0Negative() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0;
    cpu.xer = 0;
    cpu.cr = 0x01234567;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4, true)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] ==
          std::numeric_limits<uint64_t>::max());
    CHECK(((cpu.cr >> 28) & 0xF) == 0x8);
    CHECK((cpu.cr & 0x0FFFFFFF) == 0x01234567);

    return true;
}

// Rc = 0 não deve modificar o CR.
bool testADMENoRecord() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = 0;
    cpu.cr = 0xABCDEF12;

    const auto result = interpreter.execute(
        cpu,
        makeADDMEInstruction(3, 4, false)
    );

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 9);
    CHECK(cpu.cr == 0xABCDEF12);

    return true;
}

int main() {

    if (!testADDMEWithoutCarry()) return 1;
    if (!testADDMEWithCarry()) return 1;
    if (!testADMEZeroWithoutCarry()) return 1;
    if (!testADMEZeroWithCarry()) return 1;
    if (!testADDMEPreservesXER()) return 1;
    if (!testADDMECR0Positive()) return 1;
    if (!testADDMECR0Zero()) return 1;
    if (!testADDMECR0Negative()) return 1;
    if (!testADMENoRecord()) return 1;

    std::cout << "All ADDME Runtime tests passed!\n";

    return 0;
}
