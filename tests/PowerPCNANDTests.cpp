#include "PowerPCInterpreter.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t makeNAND(
    uint32_t rs,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return (31u << 26) |
           (rs << 21) |
           (ra << 16) |
           (rb << 11) |
           (476u << 1) |
           (record ? 1u : 0u);
}

int main() {

    PowerPCInterpreter interpreter;
    CpuState cpu{};

    // Teste 1: NAND entre dois valores.
    cpu.reset();
    cpu.gpr[4] = 0xF0F0F0F0u;
    cpu.gpr[5] = 0x0FF00FF0u;

    assert(
        interpreter.execute(cpu, makeNAND(4, 3, 5))
        == CpuStepResult::Executed
    );

    assert(cpu.gpr[3] == 0xFF0FFF0Fu);
    assert(cpu.pc == 4);

    // Teste 2: NAND com zero.
    cpu.reset();
    cpu.gpr[4] = 0x12345678u;
    cpu.gpr[5] = 0;

    interpreter.execute(cpu, makeNAND(4, 3, 5));

    assert(cpu.gpr[3] == 0xFFFFFFFFu);

    // Teste 3: NAND de valores com todos os bits ligados.
    cpu.reset();
    cpu.gpr[4] = 0xFFFFFFFFu;
    cpu.gpr[5] = 0xFFFFFFFFu;

    interpreter.execute(cpu, makeNAND(4, 3, 5));

    assert(cpu.gpr[3] == 0);

    // Teste 4: atualização CR0 com resultado positivo.
    cpu.reset();
    cpu.gpr[4] = 0x80000000u;
    cpu.gpr[5] = 0x80000000u;

    interpreter.execute(cpu, makeNAND(4, 3, 5, true));

    assert(cpu.gpr[3] == 0x7FFFFFFFu);
    assert(((cpu.cr >> 28) & 0xFu) == 0x4u);

    // Teste 5: atualização CR0 com resultado zero.
    cpu.reset();
    cpu.gpr[4] = 0xFFFFFFFFu;
    cpu.gpr[5] = 0xFFFFFFFFu;

    interpreter.execute(cpu, makeNAND(4, 3, 5, true));

    assert(cpu.gpr[3] == 0);
    assert(((cpu.cr >> 28) & 0xFu) == 0x2u);

    // Teste 6: atualização CR0 com resultado negativo.
    cpu.reset();
    cpu.gpr[4] = 0xAAAAAAAAu;
    cpu.gpr[5] = 0x55555555u;

    interpreter.execute(cpu, makeNAND(4, 3, 5, true));

    assert(cpu.gpr[3] == 0xFFFFFFFFu);
    assert(((cpu.cr >> 28) & 0xFu) == 0x8u);

    std::cout << "NAND Runtime Tests passed!\n";

    return 0;
}
