#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeCNTLZW(
    uint8_t ra,
    uint8_t rs,
    bool record = false
) {
    return
        (31u << 26) |
        (static_cast<uint32_t>(rs) << 21) |
        (static_cast<uint32_t>(ra) << 16) |
        (26u << 1) |
        (record ? 1u : 0u);
}

void testCNTLZWDecoder() {
    const uint32_t instruction = encodeCNTLZW(3, 4);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::CNTLZW);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 26);
    assert(decoded.rt == 4);
    assert(decoded.ra == 3);
    assert(decoded.record == false);
    assert(decoded.supported);
}

void testCNTLZWDecoderRecordEnabled() {
    const uint32_t instruction = encodeCNTLZW(5, 6, true);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::CNTLZW);
    assert(decoded.record == true);
    assert(decoded.supported);
}

void testCNTLZWDecoderRecordDisabled() {
    const uint32_t instruction = encodeCNTLZW(7, 8, false);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::CNTLZW);
    assert(decoded.record == false);
}

int main() {
    testCNTLZWDecoder();
    testCNTLZWDecoderRecordEnabled();
    testCNTLZWDecoderRecordDisabled();

    std::cout << "CNTLZW Decoder Tests Passed!" << std::endl;

    return 0;
}
