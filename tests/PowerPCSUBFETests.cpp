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

using namespace Xenon;

static uint32_t makeSUBFE(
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
        (136u << 1) |
        (record ? 1u : 0u);
}

// CA = 1: RT = RB - RA.
bool testSUBFEWithoutBorrowIn() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;
    cpu.xer = 1u << 29;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5));

    CHECK(result == CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 15);
    CHECK(((cpu.xer >> 29) & 1u) == 1u);
    CHECK(cpu.pc == 4);

    return true;
}

// CA = 0: RT = RB - RA - 1.
bool testSUBFEWithBorrowIn() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;
    cpu.xer = 0;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5));

    CHECK(result == CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 14);
    CHECK(((cpu.xer >> 29) & 1u) == 1u);
    CHECK(cpu.pc == 4);

    return true;
}

// RB == RA e CA = 1: resultado zero.
bool testSUBFEEqualWithoutBorrowIn() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 20;
    cpu.gpr[5] = 20;
    cpu.xer = 1u << 29;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5));

    CHECK(result == CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(((cpu.xer >> 29) & 1u) == 1u);

    return true;
}

// RB == RA e CA = 0: resultado UINT64_MAX.
bool testSUBFEEqualWithBorrowIn() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 20;
    cpu.gpr[5] = 20;
    cpu.xer = 0;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5));

    CHECK(result == CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == std::numeric_limits<uint64_t>::max());
    CHECK(((cpu.xer >> 29) & 1u) == 0u);

    return true;
}

// RB < RA: deve ocorrer empréstimo.
bool testSUBFEWithBorrowOut() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 30;
    cpu.gpr[5] = 10;
    cpu.xer = 1u << 29;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5));

    CHECK(result == CpuStepResult::Executed);

    CHECK(
        cpu.gpr[3] ==
        (uint64_t{10} - uint64_t{30})
    );

    CHECK(((cpu.xer >> 29) & 1u) == 0u);

    return true;
}

// Os outros bits do XER devem ser preservados.
bool testSUBFEPreservesOtherXerBits() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    const uint32_t otherBits = 0x80000005u;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;
    cpu.xer = otherBits | (1u << 29);

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5));

    CHECK(result == CpuStepResult::Executed);
    CHECK((cpu.xer & ~(1u << 29)) == otherBits);

    return true;
}

// Rc = 1: resultado positivo atualiza CR0.
bool testSUBFECr0Positive() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;
    cpu.xer = 1u << 29;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5, true));

    CHECK(result == CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x4u);

    return true;
}

// Rc = 1: resultado zero atualiza CR0.
bool testSUBFECr0Zero() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 20;
    cpu.gpr[5] = 20;
    cpu.xer = 1u << 29;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5, true));

    CHECK(result == CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x2u);

    return true;
}

// Rc = 1: resultado negativo atualiza CR0.
bool testSUBFECr0Negative() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 30;
    cpu.gpr[5] = 10;
    cpu.xer = 1u << 29;
    cpu.cr = 0;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5, true));

    CHECK(result == CpuStepResult::Executed);
    CHECK((cpu.cr >> 28) == 0x8u);

    return true;
}

// Rc = 0: CR deve permanecer inalterado.
bool testSUBFEPreservesCrWithoutRecord() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[4] = 5;
    cpu.gpr[5] = 20;
    cpu.xer = 1u << 29;
    cpu.cr = 0x12345678u;

    const uint32_t oldCr = cpu.cr;

    const auto result =
        interpreter.execute(cpu, makeSUBFE(3, 4, 5, false));

    CHECK(result == CpuStepResult::Executed);
    CHECK(cpu.cr == oldCr);

    return true;
}

int main() {
    if (!testSUBFEWithoutBorrowIn()) return 1;
    if (!testSUBFEWithBorrowIn()) return 1;
    if (!testSUBFEEqualWithoutBorrowIn()) return 1;
    if (!testSUBFEEqualWithBorrowIn()) return 1;
    if (!testSUBFEWithBorrowOut()) return 1;
    if (!testSUBFEPreservesOtherXerBits()) return 1;
    if (!testSUBFECr0Positive()) return 1;
    if (!testSUBFECr0Zero()) return 1;
    if (!testSUBFECr0Negative()) return 1;
    if (!testSUBFEPreservesCrWithoutRecord()) return 1;

    std::cout << "All SUBFE tests passed!\n";

    return 0;
}
