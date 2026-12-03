#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeADDIS(
    uint32_t rt,
    uint32_t ra,
    int32_t immediate
) {
    return
        (15u << 26) |
        (rt << 21) |
        (ra << 16) |
        (static_cast<uint32_t>(immediate) & 0xFFFFu);
}

static void testADDISDecoder() {
    const uint32_t instruction =
        makeADDIS(5, 3, 2);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::ADDIS);
    assert(decoded.rt == 5);
    assert(decoded.ra == 3);
    assert(decoded.immediate == 2);
}

static void testADDISBasic() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;
    cpu.gpr[3] = 0x1000;

    const auto result = interpreter.execute(
        cpu,
        makeADDIS(5, 3, 2)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[5] == 0x21000);
    assert(cpu.pc == 0x1004);
}

static void testADDISWithNegativeImmediate() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0;

    interpreter.execute(
        cpu,
        makeADDIS(5, 3, -1)
    );

    assert(cpu.gpr[5] == 0xFFFF0000u);
}

static void testADDISWithZeroBaseRegister() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[0] = 0x12345678;

    interpreter.execute(
        cpu,
        makeADDIS(5, 0, 1)
    );

    assert(cpu.gpr[5] == 0x00010000u);
}

static void testADDISWithNegativeResult() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0;

    interpreter.execute(
        cpu,
        makeADDIS(5, 3, -2)
    );

    assert(cpu.gpr[5] == 0xFFFE0000u);
}

static void testADDISDoesNotChangeCR() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 0x1000;
    cpu.cr = 0x12345678;

    interpreter.execute(
        cpu,
        makeADDIS(5, 3, 2)
    );

    assert(cpu.cr == 0x12345678);
}

int main() {
    testADDISDecoder();
    testADDISBasic();
    testADDISWithNegativeImmediate();
    testADDISWithZeroBaseRegister();
    testADDISWithNegativeResult();
    testADDISDoesNotChangeCR();

    return 0;
}
