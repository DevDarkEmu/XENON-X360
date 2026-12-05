#include "PowerPCInterpreter.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>
#include <limits>
#include <iostream>

using namespace Xenon;

static uint32_t encodeDIVD(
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
        (489u << 1) |
        (record ? 1u : 0u);
}

// Teste 1: divisão positiva.
void testDIVDPositive() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 100;
    cpu.gpr[5] = 10;

    const uint32_t instruction = encodeDIVD(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert(cpu.pc == 0x4004);
}

// Teste 2: divisão com resultado negativo.
void testDIVDNegative() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = static_cast<uint64_t>(-100LL);
    cpu.gpr[5] = 10;

    const uint32_t instruction = encodeDIVD(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == static_cast<uint64_t>(-10LL));
    assert(cpu.pc == 0x4004);
}

// Teste 3: divisão de dois números negativos.
void testDIVDBothNegative() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = static_cast<uint64_t>(-100LL);
    cpu.gpr[5] = static_cast<uint64_t>(-10LL);

    const uint32_t instruction = encodeDIVD(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert(cpu.pc == 0x4004);
}

// Teste 4: divisão por zero.
void testDIVDDivideByZero() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 100;
    cpu.gpr[5] = 0;

    const uint32_t instruction = encodeDIVD(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert(cpu.pc == 0x4004);
}

// Teste 5: overflow signed de 64 bits.
void testDIVDOverflow() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;

    cpu.gpr[4] =
        static_cast<uint64_t>(
            std::numeric_limits<int64_t>::min()
        );

    cpu.gpr[5] =
        static_cast<uint64_t>(-1LL);

    const uint32_t instruction = encodeDIVD(3, 4, 5);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert(cpu.pc == 0x4004);
}

// Teste 6: atualização de CR0 com resultado positivo.
void testDIVDRecordPositive() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 100;
    cpu.gpr[5] = 10;

    const uint32_t instruction =
        encodeDIVD(3, 4, 5, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 10);
    assert((cpu.cr >> 28) == 0x4);
    assert(cpu.pc == 0x4004);
}

// Teste 7: atualização de CR0 com resultado negativo.
void testDIVDRecordNegative() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = static_cast<uint64_t>(-100LL);
    cpu.gpr[5] = 10;

    const uint32_t instruction =
        encodeDIVD(3, 4, 5, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == static_cast<uint64_t>(-10LL));
    assert((cpu.cr >> 28) == 0x8);
    assert(cpu.pc == 0x4004);
}

// Teste 8: atualização de CR0 com resultado zero.
void testDIVDRecordZero() {

    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.gpr[4] = 0;
    cpu.gpr[5] = 10;

    const uint32_t instruction =
        encodeDIVD(3, 4, 5, true);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[3] == 0);
    assert((cpu.cr >> 28) == 0x2);
    assert(cpu.pc == 0x4004);
}

int main() {

    testDIVDPositive();
    testDIVDNegative();
    testDIVDBothNegative();
    testDIVDDivideByZero();
    testDIVDOverflow();
    testDIVDRecordPositive();
    testDIVDRecordNegative();
    testDIVDRecordZero();

    std::cout << "DIVD Runtime Tests Passed!" << std::endl;

    return 0;
}
