#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeEXTSW(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (986u << 1) |
           (record ? 1u : 0u);
}

static void testEXTSWDecoder() {
    const uint32_t instruction = encodeEXTSW(3, 4);
    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::EXTSW);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 986);
    assert(decoded.rt == 4);
    assert(decoded.ra == 3);
    assert(!decoded.record);
    assert(decoded.supported);
}

static void testEXTSWDecoderRecord() {
    const uint32_t instruction = encodeEXTSW(5, 6, true);
    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::EXTSW);
    assert(decoded.rt == 6);
    assert(decoded.ra == 5);
    assert(decoded.record);
    assert(decoded.supported);
}

int main() {
    testEXTSWDecoder();
    testEXTSWDecoderRecord();

    std::cout << "All EXTSW decoder tests passed!\n";
    return 0;
}
