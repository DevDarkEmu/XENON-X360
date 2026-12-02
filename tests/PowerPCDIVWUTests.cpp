#include "PowerPCInterpreter.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    PowerPCInterpreter interpreter;

    CpuState cpu{};

    // DIVWU r3, r4, r5
    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (459u << 1);

    // Teste 1: 20 / 4 = 5
    cpu.reset();
    cpu.gpr[4] = 20;
    cpu.gpr[5] = 4;

    assert(
        interpreter.execute(cpu, instruction)
        == CpuStepResult::Executed
    );

    assert(cpu.gpr[3] == 5);
    assert(cpu.pc == 4);

    // Teste 2: 7 / 2 = 3
    cpu.reset();
    cpu.gpr[4] = 7;
    cpu.gpr[5] = 2;

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 3);

    // Teste 3: divisão de valor unsigned grande
    cpu.reset();
    cpu.gpr[4] = 0xFFFFFFFFu;
    cpu.gpr[5] = 2;

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 0x7FFFFFFFu);

    // Teste 4: outro valor unsigned
    cpu.reset();
    cpu.gpr[4] = 0x80000000u;
    cpu.gpr[5] = 2;

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 0x40000000u);

    // Teste 5: divisor zero
    cpu.reset();
    cpu.gpr[4] = 20;
    cpu.gpr[5] = 0;

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 0);

    // Teste 6: atualização de CR0 com Rc ativado
    cpu.reset();
    cpu.gpr[4] = 20;
    cpu.gpr[5] = 4;

    const uint32_t recordInstruction =
        instruction | 1u;

    interpreter.execute(cpu, recordInstruction);

    assert(cpu.gpr[3] == 5);
    assert((cpu.cr & 0xF0000000u) == 0x40000000u);

    std::cout << "DIVWU Tests passed!\n";

    return 0;
}
