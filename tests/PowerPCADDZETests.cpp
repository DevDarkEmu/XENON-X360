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
// TESTE 1: ADDZE com carry de entrada igual a zero
// ============================================================

bool testADDZEWithoutCarry() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = 0;
    cpu.pc = 0x1000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 10);
    CHECK(((cpu.xer >> 29) & 1u) == 0);
    CHECK(cpu.pc == 0x1004);

    return true;
}

// ============================================================
// TESTE 2: ADDZE com carry de entrada igual a um
// ============================================================

bool testADDZEWithCarry() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = 1u << 29;
    cpu.pc = 0x2000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 11);
    CHECK(((cpu.xer >> 29) & 1u) == 0);
    CHECK(cpu.pc == 0x2004);

    return true;
}

// ============================================================
// TESTE 3: ADDZE gera carry de saída
// ============================================================

bool testADDZECarryOut() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.xer = 1u << 29;
    cpu.pc = 0x3000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(((cpu.xer >> 29) & 1u) == 1);
    CHECK(cpu.pc == 0x3004);

    return true;
}

// ============================================================
// TESTE 4: ADDZE limpa carry antigo
// e preserva outros bits do XER
// ============================================================

bool testADDZEClearCarryAndPreserveXER() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 20;

    cpu.xer =
        (1u << 29) |
        (1u << 31) |
        0x1234u;

    const uint32_t originalOtherBits =
        cpu.xer & ~(1u << 29);

    cpu.pc = 0x4000;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 21);
    CHECK(((cpu.xer >> 29) & 1u) == 0);
    CHECK((cpu.xer & ~(1u << 29)) == originalOtherBits);
    CHECK(cpu.pc == 0x4004);

    return true;
}

// ============================================================
// TESTE 5: ADDZE atualiza CR0 positivo
// ============================================================

bool testADDZECr0Positive() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = 1u << 29;
    cpu.cr = 0x01234567;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1) |
        1u;

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 11);
    CHECK(((cpu.cr >> 28) & 0xFu) == 0x4);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);

    return true;
}

// ============================================================
// TESTE 6: ADDZE atualiza CR0 zero
// ============================================================

bool testADDZECr0Zero() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.xer = 1u << 29;
    cpu.cr = 0x01234567;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1) |
        1u;

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0);
    CHECK(((cpu.cr >> 28) & 0xFu) == 0x2);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);

    return true;
}

// ============================================================
// TESTE 7: ADDZE atualiza CR0 negativo
// ============================================================

bool testADDZECr0Negative() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFEULL;
    cpu.xer = 1u << 29;
    cpu.cr = 0x01234567;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1) |
        1u;

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
    CHECK(((cpu.cr >> 28) & 0xFu) == 0x8);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);

    return true;
}

// ============================================================
// TESTE 8: ADDZE sem Rc não altera CR
// ============================================================

bool testADDZENoRecord() {

    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.xer = 1u << 29;
    cpu.cr = 0x12345678;

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1);

    const auto result =
        interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 11);
    CHECK(cpu.cr == 0x12345678);

    return true;
}

// ============================================================
// MAIN
// ============================================================

int main() {

    if (!testADDZEWithoutCarry()) return 1;
    if (!testADDZEWithCarry()) return 1;
    if (!testADDZECarryOut()) return 1;
    if (!testADDZEClearCarryAndPreserveXER()) return 1;
    if (!testADDZECr0Positive()) return 1;
    if (!testADDZECr0Zero()) return 1;
    if (!testADDZECr0Negative()) return 1;
    if (!testADDZENoRecord()) return 1;

    std::cout << "All ADDZE tests passed!\n";

    return 0;
}
