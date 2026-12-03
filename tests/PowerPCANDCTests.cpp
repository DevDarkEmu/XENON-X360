#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeANDC(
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
        (60u << 1) |
        (record ? 1u : 0u);
}

static void testANDCDecoder() {
    const uint32_t instruction =
        makeANDC(1, 2, 3);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::ANDC);
    assert(decoded.rt == 1);
    assert(decoded.ra == 2);
    assert(decoded.rb == 3);
    assert(decoded.record == false);
}

static void testANDCBasic() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[1] = 0xF0F0F0F0;
    cpu.gpr[3] = 0x0FF00FF0;

    const uint32_t instruction =
        makeANDC(1, 2, 3);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[2] == 0xF000F000);
    assert(cpu.pc == 4);
}

static void testANDCZero() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[1] = 0x00000000;
    cpu.gpr[3] = 0xFFFFFFFF;

    const uint32_t instruction =
        makeANDC(1, 2, 3);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[2] == 0x00000000);
}

static void testANDCAllBits() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[1] = 0xFFFFFFFF;
    cpu.gpr[3] = 0x00000000;

    const uint32_t instruction =
        makeANDC(1, 2, 3);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[2] == 0xFFFFFFFF);
}

static void testANDCRecord() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[1] = 0xF0F0F0F0;
    cpu.gpr[3] = 0x0FF00FF0;

    const uint32_t instruction =
        makeANDC(1, 2, 3, true);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[2] == 0xF000F000);

    // Resultado negativo: CR0 deve indicar LT.
    assert((cpu.cr & 0xF0000000u) == 0x80000000u);
}

int main() {
    testANDCDecoder();
    testANDCBasic();
    testANDCZero();
    testANDCAllBits();
    testANDCRecord();

    return 0;
}
