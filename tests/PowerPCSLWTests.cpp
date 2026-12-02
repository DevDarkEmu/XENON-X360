#include "PowerPCInterpreter.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeSLW(
    uint32_t source,
    uint32_t destination,
    uint32_t shiftRegister,
    bool record = false
) {
    return
        (31u << 26) |
        (source << 21) |
        (destination << 16) |
        (shiftRegister << 11) |
        (24u << 1) |
        (record ? 1u : 0u);
}

int main() {

    PowerPCInterpreter interpreter;
    CpuState cpu{};

    // Teste 1: deslocamento de 1 para a esquerda.
    cpu.reset();
    cpu.gpr[4] = 1;
    cpu.gpr[5] = 1;

    assert(
        interpreter.execute(cpu, encodeSLW(4, 3, 5))
        == CpuStepResult::Executed
    );

    assert(cpu.gpr[3] == 2);
    assert(cpu.pc == 4);

    // Teste 2: deslocamento de 4 posições.
    cpu.reset();
    cpu.gpr[4] = 1;
    cpu.gpr[5] = 4;

    interpreter.execute(cpu, encodeSLW(4, 3, 5));

    assert(cpu.gpr[3] == 0x10);

    // Teste 3: deslocamento de 31 posições.
    cpu.reset();
    cpu.gpr[4] = 1;
    cpu.gpr[5] = 31;

    interpreter.execute(cpu, encodeSLW(4, 3, 5));

    assert(cpu.gpr[3] == 0x80000000u);

    // Teste 4: deslocamento de 32 posições.
    cpu.reset();
    cpu.gpr[4] = 1;
    cpu.gpr[5] = 32;

    interpreter.execute(cpu, encodeSLW(4, 3, 5));

    assert(cpu.gpr[3] == 0);

    // Teste 5: bit mais significativo deslocado para fora.
    cpu.reset();
    cpu.gpr[4] = 0x80000000u;
    cpu.gpr[5] = 1;

    interpreter.execute(cpu, encodeSLW(4, 3, 5));

    assert(cpu.gpr[3] == 0);

    // Teste 6: atualização do CR0 com Rc = 1.
    cpu.reset();
    cpu.gpr[4] = 1;
    cpu.gpr[5] = 4;

    interpreter.execute(cpu, encodeSLW(4, 3, 5, true));

    assert(cpu.gpr[3] == 0x10);
    assert(((cpu.cr >> 28) & 0xFu) == 0x4u);

    std::cout << "SLW Runtime Tests passed!\n";

    return 0;
}
