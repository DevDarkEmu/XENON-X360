#include "PowerPCInterpreter.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeNOR(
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
        (124u << 1) |
        (record ? 1u : 0u);
}

int main() {

    PowerPCInterpreter interpreter;

    // Teste 1: NOR com valores diferentes.
    {
        CpuState cpu{};
        cpu.pc = 0x1000;

        cpu.gpr[3] = 0xF0F0F0F0u;
        cpu.gpr[4] = 0x0FF00FF0u;

        const uint32_t instruction =
            makeNOR(3, 5, 4);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0x000F000Fu);
        assert(cpu.pc == 0x1004);
    }

    // Teste 2: NOR com o segundo operando igual a zero.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0x12345678u;
        cpu.gpr[4] = 0;

        const uint32_t instruction =
            makeNOR(3, 5, 4);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0xEDCBA987u);
    }

    // Teste 3: NOR entre dois operandos zero.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0;
        cpu.gpr[4] = 0;

        const uint32_t instruction =
            makeNOR(3, 5, 4);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0xFFFFFFFFu);
    }

    // Teste 4: atualização do CR0 com resultado positivo.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0x00000001u;
        cpu.gpr[4] = 0x00000002u;

        const uint32_t instruction =
            makeNOR(3, 5, 4, true);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0xFFFFFFFCu);
        assert(((cpu.cr >> 28) & 0xFu) == 0x8u);
    }

    // Teste 5: atualização do CR0 com resultado zero.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0xFFFFFFFFu;
        cpu.gpr[4] = 0;

        const uint32_t instruction =
            makeNOR(3, 5, 4, true);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0);
        assert(((cpu.cr >> 28) & 0xFu) == 0x2u);
    }

    // Teste 6: atualização do CR0 com resultado negativo.
    {
        CpuState cpu{};

        cpu.gpr[3] = 0;
        cpu.gpr[4] = 0;

        const uint32_t instruction =
            makeNOR(3, 5, 4, true);

        const CpuStepResult result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[5] == 0xFFFFFFFFu);
        assert(((cpu.cr >> 28) & 0xFu) == 0x8u);
    }

    return 0;
}
