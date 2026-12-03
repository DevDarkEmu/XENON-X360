#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeXORIS(
    uint32_t rs,
    uint32_t ra,
    uint32_t immediate
) {
    return
        (27u << 26) |
        (rs << 21) |
        (ra << 16) |
        (immediate & 0xFFFFu);
}

static void testXORISDecoder() {
    const uint32_t instruction =
        makeXORIS(3, 5, 0x1234);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::XORIS);
    assert(decoded.rt == 3);
    assert(decoded.ra == 5);
    assert(decoded.immediate == 0x1234);
    assert(decoded.record == false);
}

static void testXORISBasic() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;
    cpu.gpr[3] = 0x00000000;

    const auto result = interpreter.execute(
        cpu,
        makeXORIS(3, 5, 0x1234)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[5] == 0x12340000);
    assert(cpu.pc == 0x1004);
}

static void testXORISWithExistingBits() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xAAAA5555;

    interpreter.execute(
        cpu,
        makeXORIS(3, 5, 0xFFFF)
    );

    assert(cpu.gpr[5] == 0x55555555);
}

static void testXORISZeroImmediate() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x12345678;

    interpreter.execute(
        cpu,
        makeXORIS(3, 5, 0)
    );

    assert(cpu.gpr[5] == 0x12345678);
}

static void testXORISDoesNotChangeCR() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x80000000;
    cpu.cr = 0x12345678;

    interpreter.execute(
        cpu,
        makeXORIS(3, 5, 0xFFFF)
    );

    assert(cpu.cr == 0x12345678);
}

int main() {
    testXORISDecoder();
    testXORISBasic();
    testXORISWithExistingBits();
    testXORISZeroImmediate();
    testXORISDoesNotChangeCR();

    return 0;
}
