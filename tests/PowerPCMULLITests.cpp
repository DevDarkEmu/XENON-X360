#include "PowerPCInterpreter.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeMULLI(
    uint8_t rt,
    uint8_t ra,
    int16_t immediate
) {
    return
        (7u << 26) |
        (static_cast<uint32_t>(rt) << 21) |
        (static_cast<uint32_t>(ra) << 16) |
        static_cast<uint16_t>(immediate);
}

int main() {

    PowerPCInterpreter interpreter;

    // Teste 1: multiplicação positiva
    {
        CpuState cpu{};

        cpu.pc = 0x1000;
        cpu.gpr[4] = 6;

        const uint32_t instruction =
            encodeMULLI(3, 4, 7);

        const auto result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 42);
        assert(cpu.pc == 0x1004);
    }

    // Teste 2: imediato negativo
    {
        CpuState cpu{};

        cpu.pc = 0x2000;
        cpu.gpr[4] = 6;

        const uint32_t instruction =
            encodeMULLI(3, 4, -5);

        const auto result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == static_cast<uint64_t>(-30LL));
        assert(cpu.pc == 0x2004);
    }

    // Teste 3: operando negativo
    {
        CpuState cpu{};

        cpu.pc = 0x3000;
        cpu.gpr[4] = static_cast<uint64_t>(-6LL);

        const uint32_t instruction =
            encodeMULLI(3, 4, 5);

        const auto result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == static_cast<uint64_t>(-30LL));
        assert(cpu.pc == 0x3004);
    }

    // Teste 4: resultado completo de 64 bits
    {
        CpuState cpu{};

        cpu.pc = 0x4000;
        cpu.gpr[4] = 0x40000000ULL;

        const uint32_t instruction =
            encodeMULLI(3, 4, 4);

        const auto result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 0x100000000ULL);
        assert(cpu.pc == 0x4004);
    }

    // Teste 5: utilização do GPR0 como operando
    {
        CpuState cpu{};

        cpu.pc = 0x5000;
        cpu.gpr[0] = 3;

        const uint32_t instruction =
            encodeMULLI(3, 0, 4);

        const auto result =
            interpreter.execute(cpu, instruction);

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 12);
        assert(cpu.pc == 0x5004);
    }

    std::cout << "MULLI Execution Tests passed!\n";

    return 0;
}
