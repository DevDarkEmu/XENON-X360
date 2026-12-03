#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeADD(
    uint32_t rt,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (rt << 21) |
        (ra << 16) |
        (rb << 11) |
        (266u << 1) |
        (record ? 1u : 0u);
}

static void testADDDecoder() {
    const uint32_t instruction = makeADD(5, 3, 4);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::ADD);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 266);
    assert(decoded.rt == 5);
    assert(decoded.ra == 3);
    assert(decoded.rb == 4);
    assert(decoded.record == false);
}

static void testADDRecordBit() {
    const uint32_t instruction = makeADD(5, 3, 4, true);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::ADD);
    assert(decoded.record == true);
}

int main() {
    testADDDecoder();
    testADDRecordBit();

    return 0;
}
