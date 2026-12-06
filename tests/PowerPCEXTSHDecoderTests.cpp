#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeEXTSH(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (922u << 1) |
           (record ? 1u : 0u);
}

static void testEXTSHDecoder() {
    const uint32_t instruction = encodeEXTSH(3, 4);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::EXTSH);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 922);
    assert(decoded.rt == 4);
    assert(decoded.ra == 3);
    assert(!decoded.record);
    assert(decoded.supported);
}

static void testEXTSHDecoderRecord() {
    const uint32_t instruction = encodeEXTSH(5, 6, true);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::EXTSH);
    assert(decoded.rt == 6);
    assert(decoded.ra == 5);
    assert(decoded.record);
    assert(decoded.supported);
}

int main() {
    testEXTSHDecoder();
    testEXTSHDecoderRecord();

    std::cout << "All EXTSH decoder tests passed!\n";
    return 0;
}
