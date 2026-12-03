#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeSUBF(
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
        (40u << 1) |
        (record ? 1u : 0u);
}

static void testSUBFDecoder() {
    const uint32_t instruction =
        makeSUBF(5, 3, 4);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::SUBF);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 40);
    assert(decoded.rt == 5);
    assert(decoded.ra == 3);
    assert(decoded.rb == 4);
}

static void testSUBFRecordBit() {
    const uint32_t instruction =
        makeSUBF(5, 3, 4, true);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::SUBF);
    assert(decoded.record == true);
}

int main() {
    testSUBFDecoder();
    testSUBFRecordBit();

    return 0;
}
