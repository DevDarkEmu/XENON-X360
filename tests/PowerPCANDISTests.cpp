#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeANDI(
    uint32_t rs,
    uint32_t ra,
    uint32_t uimm
) {
    return
        (28u << 26) |
        (rs << 21) |
        (ra << 16) |
        (uimm & 0xFFFFu);
}

static void testANDIDecoder() {

    const uint32_t instruction =
        makeANDI(3, 4, 0x1234);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::ANDI);
    assert(decoded.opcode == 28);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.immediate == 0x1234);
    assert(decoded.record);
}

static void testANDIBasic() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xFFFFFFFFu;

    const uint32_t instruction =
        makeANDI(3, 4, 0x1234);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[4] == 0x1234u);
    assert(cpu.pc == 4);
}

static void testANDIMask() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xFFFF00FFu;

    const uint32_t instruction =
        makeANDI(3, 4, 0x00FF);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[4] == 0x00FFu);
}

static void testANDIZero() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xFFFFFFFFu;

    const uint32_t instruction =
        makeANDI(3, 4, 0x0000);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[4] == 0);
}

static void testANDICR0Greater() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xFFFFFFFFu;

    const uint32_t instruction =
        makeANDI(3, 4, 0x8000);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[4] == 0x8000u);

    // Resultado positivo: CR0.GT.
    assert((cpu.cr & 0xF0000000u) == 0x40000000u);
}

static void testANDICR0Equal() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0;

    const uint32_t instruction =
        makeANDI(3, 4, 0xFFFF);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[4] == 0);

    // Resultado zero: CR0.EQ.
    assert((cpu.cr & 0xF0000000u) == 0x20000000u);
}

int main() {

    testANDIDecoder();
    testANDIBasic();
    testANDIMask();
    testANDIZero();
    testANDICR0Greater();
    testANDICR0Equal();

    return 0;
}
