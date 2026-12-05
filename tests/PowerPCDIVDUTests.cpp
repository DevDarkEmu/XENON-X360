#include "PowerPCInterpreter.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>

using namespace Xenon;

static uint32_t encodeDIVDU(
    uint8_t rt,
    uint8_t ra,
    uint8_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (static_cast<uint32_t>(rt) << 21) |
        (static_cast<uint32_t>(ra) << 16) |
        (static_cast<uint32_t>(rb) << 11) |
        (457u << 1) |
        (record ? 1u : 0u);
}

// Teste 1: divisão positiva.
void testDIVDUPositive() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 100;
    cpu.gpr[5] = 10;

    const uint32_t instruction = encodeDIVDU(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert(cpu.pc == 0x4004);
}

// Teste 2: divisão com resto.
void testDIVDURemainder() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 101;
    cpu.gpr[5] = 10;

    const uint32_t instruction = encodeDIVDU(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert(cpu.pc == 0x4004);
}

// Teste 3: divisão de valores grandes de 64 bits.
void testDIVDULargeValues() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] =
        std::numeric_limits<uint64_t>::max();

    cpu.gpr[5] = 2;

    const uint32_t instruction = encodeDIVDU(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0x7FFFFFFFFFFFFFFFULL);
    assert(cpu.pc == 0x4004);
}

// Teste 4: divisor maior que o dividendo.
void testDIVDUDivisorGreaterThanDividend() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 5;
    cpu.gpr[5] = 10;

    const uint32_t instruction = encodeDIVDU(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert(cpu.pc == 0x4004);
}

// Teste 5: divisão por zero.
void testDIVDUDivideByZero() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 100;
    cpu.gpr[5] = 0;

    const uint32_t instruction = encodeDIVDU(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert(cpu.pc == 0x4004);
}

// Teste 6: atualização de CR0 com resultado positivo.
void testDIVDURecordPositive() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 100;
    cpu.gpr[5] = 10;

    const uint32_t instruction =
        encodeDIVDU(3, 4, 5, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert((cpu.cr >> 28) == 0x4);
    assert(cpu.pc == 0x4004);
}

// Teste 7: atualização de CR0 com resultado zero.
void testDIVDURecordZero() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 0;
    cpu.gpr[5] = 10;

    const uint32_t instruction =
        encodeDIVDU(3, 4, 5, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert((cpu.cr >> 28) == 0x2);
    assert(cpu.pc == 0x4004);
}

// Teste 8: preservação de outros campos do CR.
void testDIVDURecordPreservesOtherCRFields() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 100;
    cpu.gpr[5] = 10;

    cpu.cr = 0x0FFFFFFF;

    const uint32_t instruction =
        encodeDIVDU(3, 4, 5, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert(cpu.cr == 0x4FFFFFFF);
    assert(cpu.pc == 0x4004);
}

int main() {

    testDIVDUPositive();
    testDIVDURemainder();
    testDIVDULargeValues();
    testDIVDUDivisorGreaterThanDividend();
    testDIVDUDivideByZero();
    testDIVDURecordPositive();
    testDIVDURecordZero();
    testDIVDURecordPreservesOtherCRFields();

    std::cout << "DIVDU Runtime Tests Passed!" << std::endl;

    return 0;
}
