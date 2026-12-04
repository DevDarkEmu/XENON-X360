#include "PowerPCInterpreter.h"
#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>

using namespace Xenon;

static uint32_t makeSUBFZE(
    uint32_t rt,
    uint32_t ra,
    bool record
) {
    return
        (31u << 26) |
        (rt << 21) |
        (ra << 16) |
        (200u << 1) |
        (record ? 1u : 0u);
}

static void runTest(
    uint64_t input,
    bool carryIn,
    uint64_t expectedResult,
    bool expectedCarryOut,
    bool record,
    uint32_t initialCr,
    uint32_t initialXer
) {
    CpuState cpu{};
    PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;
    cpu.gpr[4] = input;
    cpu.cr = initialCr;

    const uint32_t carryBit = 1u << 29;

    cpu.xer = (initialXer & ~carryBit) |
        (carryIn ? carryBit : 0u);

    const uint32_t instruction =
        makeSUBFZE(3, 4, record);

    const CpuStepResult result =
        interpreter.execute(cpu, instruction);

    assert(result == CpuStepResult::Executed);

    assert(cpu.gpr[3] == expectedResult);
    assert(cpu.pc == 0x1004);

    const bool actualCarry =
        (cpu.xer & carryBit) != 0;

    assert(actualCarry == expectedCarryOut);

    const uint32_t expectedXer =
        (initialXer & ~carryBit) |
        (expectedCarryOut ? carryBit : 0u);

    assert(cpu.xer == expectedXer);

    if (record) {

        uint32_t condition = 0;

        if ((expectedResult & 0x8000000000000000ULL) != 0) {
            condition = 0x8;
        }
        else if (expectedResult == 0) {
            condition = 0x2;
        }
        else {
            condition = 0x4;
        }

        condition |= (cpu.xer >> 31) & 1u;

        const uint32_t expectedCr =
            (initialCr & 0x0FFFFFFFu) |
            (condition << 28);

        assert(cpu.cr == expectedCr);
    }
    else {
        assert(cpu.cr == initialCr);
    }
}

int main() {

    // CA = 0, RA = 0.
    runTest(
        0,
        false,
        std::numeric_limits<uint64_t>::max(),
        false,
        false,
        0x12345678u,
        0x80000000u
    );

    // CA = 1, RA = 0.
    runTest(
        0,
        true,
        0,
        true,
        true,
        0x12345678u,
        0x80000000u
    );

    // CA = 0, RA diferente de zero.
    runTest(
        10,
        false,
        ~uint64_t{10},
        false,
        true,
        0x12345678u,
        0
    );

    // CA = 1, RA diferente de zero.
    runTest(
        10,
        true,
        ~uint64_t{10} + 1u,
        false,
        false,
        0x87654321u,
        0
    );

    // RA = UINT64_MAX, CA = 0.
    runTest(
        std::numeric_limits<uint64_t>::max(),
        false,
        0,
        false,
        true,
        0,
        0
    );

    // RA = UINT64_MAX, CA = 1.
    runTest(
        std::numeric_limits<uint64_t>::max(),
        true,
        1,
        false,
        true,
        0,
        0
    );

    std::cout << "SUBFZE Runtime Tests Passed!" << std::endl;

    return 0;
}
