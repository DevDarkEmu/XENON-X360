#include "PowerPCInterpreter.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    PowerPCInterpreter interpreter;

    CpuState cpu{};

    // SRW r3, r4, r5
    const uint32_t instruction =
        (31u << 26) |
        (4u << 21) |
        (3u << 16) |
        (5u << 11) |
        (536u << 1);

    // Teste 1: 0x80000000 >> 1
    cpu.reset();
    cpu.gpr[4] = 0x80000000u;
    cpu.gpr[5] = 1;

    assert(
        interpreter.execute(cpu, instruction)
        == CpuStepResult::Executed
    );

    assert(cpu.gpr[3] == 0x40000000u);
    assert(cpu.pc == 4);

    // Teste 2: 0xFFFFFFFF >> 4
    cpu.reset();
    cpu.gpr[4] = 0xFFFFFFFFu;
    cpu.gpr[5] = 4;

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 0x0FFFFFFFu);

    // Teste 3: deslocamento de 31 bits
    cpu.reset();
    cpu.gpr[4] = 0x80000000u;
    cpu.gpr[5] = 31;

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 1);

    // Teste 4: deslocamento de 32 bits
    cpu.reset();
    cpu.gpr[4] = 0xFFFFFFFFu;
    cpu.gpr[5] = 32;

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[3] == 0);

    // Teste 5: atualização do CR0 com Rc ativado
    cpu.reset();
    cpu.gpr[4] = 0x80000000u;
    cpu.gpr[5] = 1;

    const uint32_t recordInstruction =
        instruction | 1u;

    interpreter.execute(cpu, recordInstruction);

    assert(cpu.gpr[3] == 0x40000000u);
    assert((cpu.cr & 0xF0000000u) == 0x40000000u);

    // Teste 6: resultado zero com Rc ativado
    cpu.reset();
    cpu.gpr[4] = 0xFFFFFFFFu;
    cpu.gpr[5] = 32;

    interpreter.execute(cpu, recordInstruction);

    assert(cpu.gpr[3] == 0);
    assert((cpu.cr & 0xF0000000u) == 0x20000000u);

    std::cout << "SRW Tests passed!\n";

    return 0;
}
