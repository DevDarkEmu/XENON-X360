#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeORI(
    uint32_t rs,
    uint32_t ra,
    uint32_t immediate
) {
    return
        (24u << 26) |
        (rs << 21) |
        (ra << 16) |
        (immediate & 0xFFFFu);
}

static void testORIDecoder() {
    const uint32_t instruction =
        makeORI(3, 5, 0x1234);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::ORI);
    assert(decoded.rt == 3);
    assert(decoded.ra == 5);
    assert(decoded.immediate == 0x1234);
    assert(decoded.record == false);
}

static void testORIBasic() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;
    cpu.gpr[3] = 0x00000000;

    const auto result = interpreter.execute(
        cpu,
        makeORI(3, 5, 0x1234)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[5] == 0x00001234);
    assert(cpu.pc == 0x1004);
}

static void testORIWithExistingBits() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0xAAAA0000;

    interpreter.execute(
        cpu,
        makeORI(3, 5, 0x5555)
    );

    assert(cpu.gpr[5] == 0xAAAA5555);
}

static void testORIZeroImmediate() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x12345678;

    interpreter.execute(
        cpu,
        makeORI(3, 5, 0)
    );

    assert(cpu.gpr[5] == 0x12345678);
}

static void testORIDoesNotChangeCR() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x80000000;
    cpu.cr = 0x12345678;

    interpreter.execute(
        cpu,
        makeORI(3, 5, 0xFFFF)
    );

    assert(cpu.cr == 0x12345678);
}

int main() {
    testORIDecoder();
    testORIBasic();
    testORIWithExistingBits();
    testORIZeroImmediate();
    testORIDoesNotChangeCR();

    return 0;
}
