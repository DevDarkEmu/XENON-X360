#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeANDIS(
    uint32_t rs,
    uint32_t ra,
    uint32_t uimm
) {
    return
        (29u << 26) |
        (rs << 21) |
        (ra << 16) |
        (uimm & 0xFFFFu);
}

static void testANDISDecoder() {

    const uint32_t instruction =
        makeANDIS(3, 4, 0x1234);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::ANDIS);
    assert(decoded.opcode == 29);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.immediate == 0x1234);
    assert(decoded.record);
}

static void testANDISBasic() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xFFFFFFFFu;

    const uint32_t instruction =
        makeANDIS(3, 4, 0x1234);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[4] == 0x12340000u);
    assert(cpu.pc == 4);
}

static void testANDISMask() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xFFFF0000u;

    const uint32_t instruction =
        makeANDIS(3, 4, 0x00FF);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[4] == 0x00FF0000u);
}

static void testANDISZero() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x0000FFFFu;

    const uint32_t instruction =
        makeANDIS(3, 4, 0xFFFF);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[4] == 0);
}

static void testANDISCR0() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xFFFFFFFFu;

    const uint32_t instruction =
        makeANDIS(3, 4, 0x8000);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[4] == 0x80000000u);

    // Resultado negativo: CR0.LT.
    assert((cpu.cr & 0xF0000000u) == 0x80000000u);
}

static void testANDISCR0Equal() {

    CpuState cpu{};
    cpu.reset();

    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0;

    const uint32_t instruction =
        makeANDIS(3, 4, 0xFFFF);

    interpreter.execute(cpu, instruction);

    assert(cpu.gpr[4] == 0);

    // Resultado zero: CR0.EQ.
    assert((cpu.cr & 0xF0000000u) == 0x20000000u);
}

int main() {

    testANDISDecoder();
    testANDISBasic();
    testANDISMask();
    testANDISZero();
    testANDISCR0();
    testANDISCR0Equal();

    return 0;
}
