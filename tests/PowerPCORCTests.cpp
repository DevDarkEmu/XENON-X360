#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeORC(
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
        (412u << 1) |
        (record ? 1u : 0u);
}

int main() {

    PowerPCInterpreter interpreter;

    // Teste 1: operação ORC básica.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0xF0F0F0F0u;
        cpu.gpr[4] = 0x0FF00FF0u;

        const uint32_t instruction =
            makeORC(3, 5, 4);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0xF0FFF0FFu);
        assert(cpu.pc == 4);
    }

    // Teste 2: ORC com segundo operando igual a zero.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0x12345678u;
        cpu.gpr[4] = 0;

        const uint32_t instruction =
            makeORC(3, 5, 4);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0xFFFFFFFFu);
    }

    // Teste 3: ORC com todos os bits do segundo operando em 1.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0x12345678u;
        cpu.gpr[4] = 0xFFFFFFFFu;

        const uint32_t instruction =
            makeORC(3, 5, 4);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0x12345678u);
    }

    // Teste 4: atualização do CR0 com Rc = 1.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0x00000000u;
        cpu.gpr[4] = 0xFFFFFFFFu;

        const uint32_t instruction =
            makeORC(3, 5, 4, true);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0);
        assert((cpu.cr >> 28 & 0xFu) == 0x2u);
    }

    // Teste 5: resultado negativo atualiza o CR0.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0x80000000u;
        cpu.gpr[4] = 0xFFFFFFFFu;

        const uint32_t instruction =
            makeORC(3, 5, 4, true);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0x80000000u);
        assert((cpu.cr >> 28 & 0xFu) == 0x8u);
    }

    return 0;
}
