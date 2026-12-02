#include "PowerPCInterpreter.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t makeSRAWI(
    uint32_t sourceReg,
    uint32_t destinationReg,
    uint32_t shiftAmount,
    bool record = false
) {
    return
        (31u << 26) |
        (sourceReg << 21) |
        (destinationReg << 16) |
        (shiftAmount << 11) |
        (824u << 1) |
        (record ? 1u : 0u);
}

int main() {
    PowerPCInterpreter interpreter;
    CpuState cpu{};

    // Teste 1: deslocamento aritmético positivo.
    cpu.gpr[4] = 0x00000008u;
    cpu.pc = 0x1000;

    assert(
        interpreter.execute(
            cpu,
            makeSRAWI(4, 3, 1)
        ) == CpuStepResult::Executed
    );

    assert(cpu.gpr[3] == 0x00000004u);
    assert(cpu.pc == 0x1004);

    // Teste 2: valor negativo com CA = 0.
    cpu.gpr[4] = 0x80000000u;
    cpu.xer = 0;

    interpreter.execute(cpu, makeSRAWI(4, 3, 1));

    assert(cpu.gpr[3] == 0xFFFFFFFFC0000000ull);
    assert((cpu.xer & (1u << 29)) == 0);

    // Teste 3: valor negativo com CA = 1.
    cpu.gpr[4] = 0x80000001u;
    cpu.xer = 0;

    interpreter.execute(cpu, makeSRAWI(4, 3, 1));

    assert(cpu.gpr[3] == 0xFFFFFFFFC0000000ull);
    assert((cpu.xer & (1u << 29)) != 0);

    // Teste 4: deslocamento zero.
    cpu.gpr[4] = 0x80000001u;
    cpu.xer = 0;

    interpreter.execute(cpu, makeSRAWI(4, 3, 0));

    assert(cpu.gpr[3] == 0xFFFFFFFF80000001ull);
    assert((cpu.xer & (1u << 29)) == 0);

    // Teste 5: atualização do CR0 com Rc = 1.
    cpu.gpr[4] = 0x00000008u;
    cpu.cr = 0;

    interpreter.execute(cpu, makeSRAWI(4, 3, 1, true));

    // Resultado positivo: CR0 deve indicar GT.
    assert(((cpu.cr >> 28) & 0xFu) == 0x4u);

    std::cout << "SRAWI Runtime Tests passed!\n";

    return 0;
}
