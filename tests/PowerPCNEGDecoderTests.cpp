#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeNEG(
    uint8_t rt,
    uint8_t ra,
    bool record = false
) {
    return
        (31u << 26) |
        (static_cast<uint32_t>(rt) << 21) |
        (static_cast<uint32_t>(ra) << 16) |
        (104u << 1) |
        (record ? 1u : 0u);
}

void testNEGDecoder() {
    const uint32_t instruction = encodeNEG(3, 4);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::NEG);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 104);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.record == false);
    assert(decoded.supported);
}

void testNEGDecoderRecordEnabled() {
    const uint32_t instruction = encodeNEG(5, 6, true);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::NEG);
    assert(decoded.record == true);
    assert(decoded.supported);
}

void testNEGDecoderRecordDisabled() {
    const uint32_t instruction = encodeNEG(7, 8, false);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::NEG);
    assert(decoded.record == false);
}

int main() {
    testNEGDecoder();
    testNEGDecoderRecordEnabled();
    testNEGDecoderRecordDisabled();

    std::cout << "NEG Decoder Tests Passed!" << std::endl;

    return 0;
}
