#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeEQV(
    uint32_t rs,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (rs << 21) |
        (ra << 16) |
        (rb << 11) |
        (284u << 1) |
        (record ? 1u : 0u);
}

int main() {

    PowerPCInterpreter interpreter;
    CpuState cpu{};

    // Teste 1: operação EQV básica.
    cpu.gpr[7] = 0xF0F0F0F0u;
    cpu.gpr[12] = 0x0FF00FF0u;
    cpu.pc = 0x1000;

    CpuStepResult result = interpreter.execute(
        cpu,
        makeEQV(7, 10, 12)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[10] == 0x00FF00FFu);
    assert(cpu.pc == 0x1004);

    // Teste 2: operandos iguais produzem todos os bits 1.
    cpu = CpuState{};
    cpu.gpr[7] = 0x12345678u;
    cpu.gpr[12] = 0x12345678u;

    result = interpreter.execute(
        cpu,
        makeEQV(7, 10, 12)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[10] == 0xFFFFFFFFu);

    // Teste 3: operandos complementares produzem zero.
    cpu = CpuState{};
    cpu.gpr[7] = 0xAAAAAAAAu;
    cpu.gpr[12] = 0x55555555u;

    result = interpreter.execute(
        cpu,
        makeEQV(7, 10, 12)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[10] == 0x00000000u);

    // Teste 4: atualização CR0 com resultado positivo.
    cpu = CpuState{};
    cpu.gpr[7] = 0xF0F0F0F0u;
    cpu.gpr[12] = 0x0FF00FF0u;

    result = interpreter.execute(
        cpu,
        makeEQV(7, 10, 12, true)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[10] == 0x00FF00FFu);
    assert((cpu.cr >> 28) == 0x4u);

    // Teste 5: atualização CR0 com resultado zero.
    cpu = CpuState{};
    cpu.gpr[7] = 0xAAAAAAAAu;
    cpu.gpr[12] = 0x55555555u;

    result = interpreter.execute(
        cpu,
        makeEQV(7, 10, 12, true)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[10] == 0);
    assert((cpu.cr >> 28) == 0x2u);

    // Teste 6: atualização CR0 com resultado negativo.
    cpu = CpuState{};
    cpu.gpr[7] = 0x00000000u;
    cpu.gpr[12] = 0x00000000u;

    result = interpreter.execute(
        cpu,
        makeEQV(7, 10, 12, true)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[10] == 0xFFFFFFFFu);
    assert((cpu.cr >> 28) == 0x8u);

    // Teste 7: preservação do restante do CR.
    cpu = CpuState{};
    cpu.cr = 0x01234567u;
    cpu.gpr[7] = 0;
    cpu.gpr[12] = 0;

    result = interpreter.execute(
        cpu,
        makeEQV(7, 10, 12, true)
    );

    assert(result == CpuStepResult::Executed);
    assert((cpu.cr & 0x0FFFFFFFu) == 0x01234567u);

    return 0;
}
