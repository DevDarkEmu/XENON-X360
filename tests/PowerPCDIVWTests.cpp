#include "PowerPCInterpreter.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t makeDIVW(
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
        (491u << 1) |
        (record ? 1u : 0u);
}

int main() {

    PowerPCInterpreter interpreter;
    CpuState cpu{};

    // Teste 1: divisão positiva
    cpu.reset();
    cpu.gpr[4] = 20;
    cpu.gpr[5] = 4;

    assert(
        interpreter.execute(
            cpu,
            makeDIVW(3, 4, 5)
        ) == CpuStepResult::Executed
    );

    assert(cpu.gpr[3] == 5);
    assert(cpu.pc == 4);

    // Teste 2: divisão com resultado negativo
    cpu.reset();
    cpu.gpr[4] = static_cast<uint64_t>(-20LL);
    cpu.gpr[5] = 4;

    interpreter.execute(cpu, makeDIVW(3, 4, 5));

    assert(
        cpu.gpr[3] ==
        static_cast<uint64_t>(-5LL)
    );

    // Teste 3: divisão negativa por negativa
    cpu.reset();
    cpu.gpr[4] = static_cast<uint64_t>(-20LL);
    cpu.gpr[5] = static_cast<uint64_t>(-4LL);

    interpreter.execute(cpu, makeDIVW(3, 4, 5));

    assert(cpu.gpr[3] == 5);

    // Teste 4: divisão com resto
    cpu.reset();
    cpu.gpr[4] = 7;
    cpu.gpr[5] = 2;

    interpreter.execute(cpu, makeDIVW(3, 4, 5));

    assert(cpu.gpr[3] == 3);

    // Teste 5: divisão por zero
    cpu.reset();
    cpu.gpr[4] = 100;
    cpu.gpr[5] = 0;

    interpreter.execute(cpu, makeDIVW(3, 4, 5));

    assert(cpu.gpr[3] == 0);

    // Teste 6: overflow de divisão
    cpu.reset();
    cpu.gpr[4] = 0x80000000u;
    cpu.gpr[5] = 0xFFFFFFFFu;

    interpreter.execute(cpu, makeDIVW(3, 4, 5));

    assert(cpu.gpr[3] == 0);

    // Teste 7: atualização do CR0 com resultado positivo
    cpu.reset();
    cpu.gpr[4] = 20;
    cpu.gpr[5] = 4;

    interpreter.execute(cpu, makeDIVW(3, 4, 5, true));

    assert((cpu.cr & 0xF0000000u) == 0x40000000u);

    // Teste 8: atualização do CR0 com resultado negativo
    cpu.reset();
    cpu.gpr[4] = static_cast<uint64_t>(-20LL);
    cpu.gpr[5] = 4;

    interpreter.execute(cpu, makeDIVW(3, 4, 5, true));

    assert((cpu.cr & 0xF0000000u) == 0x80000000u);

    // Teste 9: atualização do CR0 com resultado zero
    cpu.reset();
    cpu.gpr[4] = 0;
    cpu.gpr[5] = 4;

    interpreter.execute(cpu, makeDIVW(3, 4, 5, true));

    assert((cpu.cr & 0xF0000000u) == 0x20000000u);

    std::cout << "DIVW Runtime Tests passed!\n";

    return 0;
}
