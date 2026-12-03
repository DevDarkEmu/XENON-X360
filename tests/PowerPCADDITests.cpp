#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeADDI(
    uint32_t rt,
    uint32_t ra,
    int32_t immediate
) {
    return
        (14u << 26) |
        (rt << 21) |
        (ra << 16) |
        (static_cast<uint32_t>(immediate) & 0xFFFFu);
}

static void testADDIDecoder() {
    const uint32_t instruction =
        makeADDI(5, 3, 100);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::ADDI);
    assert(decoded.rt == 5);
    assert(decoded.ra == 3);
    assert(decoded.immediate == 100);
}

static void testADDIBasic() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;
    cpu.gpr[3] = 200;

    const auto result = interpreter.execute(
        cpu,
        makeADDI(5, 3, 100)
    );

    assert(result == CpuStepResult::Executed);
    assert(cpu.gpr[5] == 300);
    assert(cpu.pc == 0x1004);
}

static void testADDIWithNegativeImmediate() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 100;

    interpreter.execute(
        cpu,
        makeADDI(5, 3, -20)
    );

    assert(cpu.gpr[5] == 80);
}

static void testADDIWithZeroBaseRegister() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[0] = 500;

    interpreter.execute(
        cpu,
        makeADDI(5, 0, 25)
    );

    assert(cpu.gpr[5] == 25);
}

static void testADDIWithNegativeResult() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 10;

    interpreter.execute(
        cpu,
        makeADDI(5, 3, -20)
    );

    assert(
        static_cast<uint32_t>(cpu.gpr[5]) ==
        0xFFFFFFF6u
    );
}

static void testADDIDoesNotChangeCR() {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.gpr[3] = 100;
    cpu.cr = 0x12345678;

    interpreter.execute(
        cpu,
        makeADDI(5, 3, 50)
    );

    assert(cpu.cr == 0x12345678);
}

int main() {
    testADDIDecoder();
    testADDIBasic();
    testADDIWithNegativeImmediate();
    testADDIWithZeroBaseRegister();
    testADDIWithNegativeResult();
    testADDIDoesNotChangeCR();

    return 0;
}
