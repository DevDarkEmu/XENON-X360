#include "PowerPCInterpreter.h"
#include "CpuState.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeMULLW(
    uint8_t rt,
    uint8_t ra,
    uint8_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (static_cast<uint32_t>(rt) << 21) |
        (static_cast<uint32_t>(ra) << 16) |
        (static_cast<uint32_t>(rb) << 11) |
        (235u << 1) |
        (record ? 1u : 0u);
}

int main() {

    PowerPCInterpreter interpreter;

    // Teste 1: multiplicação positiva
    {
        CpuState cpu{};

        cpu.pc = 0x1000;
        cpu.gpr[4] = 6;
        cpu.gpr[5] = 7;

        const auto result = interpreter.execute(
            cpu,
            encodeMULLW(3, 4, 5)
        );

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 42);
        assert(cpu.pc == 0x1004);
    }

    // Teste 2: multiplicação com operando negativo
    {
        CpuState cpu{};

        cpu.pc = 0x2000;
        cpu.gpr[4] = static_cast<uint64_t>(-6LL);
        cpu.gpr[5] = 5;

        const auto result = interpreter.execute(
            cpu,
            encodeMULLW(3, 4, 5)
        );

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 0xFFFFFFFFFFFFFFE2ULL);
        assert(cpu.pc == 0x2004);
    }

    // Teste 3: multiplicação de dois números negativos
    {
        CpuState cpu{};

        cpu.pc = 0x3000;
        cpu.gpr[4] = static_cast<uint64_t>(-6LL);
        cpu.gpr[5] = static_cast<uint64_t>(-5LL);

        const auto result = interpreter.execute(
            cpu,
            encodeMULLW(3, 4, 5)
        );

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 30);
        assert(cpu.pc == 0x3004);
    }

    // Teste 4: truncamento para os 32 bits inferiores
    {
        CpuState cpu{};

        cpu.pc = 0x4000;
        cpu.gpr[4] = 0x40000000u;
        cpu.gpr[5] = 4;

        const auto result = interpreter.execute(
            cpu,
            encodeMULLW(3, 4, 5)
        );

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 0);
        assert(cpu.pc == 0x4004);
    }

    // Teste 5: atualização do CR0 com resultado positivo
    {
        CpuState cpu{};

        cpu.pc = 0x5000;
        cpu.gpr[4] = 6;
        cpu.gpr[5] = 7;

        const auto result = interpreter.execute(
            cpu,
            encodeMULLW(3, 4, 5, true)
        );

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 42);
        assert((cpu.cr >> 28) == 0x4);
        assert(cpu.pc == 0x5004);
    }

    // Teste 6: atualização do CR0 com resultado zero
    {
        CpuState cpu{};

        cpu.pc = 0x6000;
        cpu.gpr[4] = 0;
        cpu.gpr[5] = 10;

        const auto result = interpreter.execute(
            cpu,
            encodeMULLW(3, 4, 5, true)
        );

        assert(result == CpuStepResult::Executed);
        assert(cpu.gpr[3] == 0);
        assert((cpu.cr >> 28) == 0x2);
        assert(cpu.pc == 0x6004);
    }

    std::cout << "MULLW Execution Tests passed!\n";

    return 0;
}
