#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeCNTLZD(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (58u << 1) |
           (record ? 1u : 0u);
}

void testCNTLZDDecoder() {
    const uint32_t instruction =
        encodeCNTLZD(3, 4);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::CNTLZD);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 58);
    assert(decoded.rt == 4);
    assert(decoded.ra == 3);
    assert(decoded.record == false);
    assert(decoded.supported);
}

void testCNTLZDDecoderRecord() {
    const uint32_t instruction =
        encodeCNTLZD(5, 6, true);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::CNTLZD);
    assert(decoded.rt == 6);
    assert(decoded.ra == 5);
    assert(decoded.record == true);
    assert(decoded.supported);
}

int main() {
    testCNTLZDDecoder();
    testCNTLZDDecoderRecord();

    std::cout << "All CNTLZD decoder tests passed!\n";

    return 0;
}
