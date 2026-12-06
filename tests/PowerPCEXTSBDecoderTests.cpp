#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeEXTSB(
    uint8_t destination,
    uint8_t source,
    bool record = false
) {
    return (31u << 26) |
           (static_cast<uint32_t>(source) << 21) |
           (static_cast<uint32_t>(destination) << 16) |
           (954u << 1) |
           (record ? 1u : 0u);
}

static void testEXTSBDecode() {
    const uint32_t instruction = encodeEXTSB(3, 4);
    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::EXTSB);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 954);
    assert(decoded.rt == 4);
    assert(decoded.ra == 3);
    assert(decoded.supported);
    assert(!decoded.record);
}

static void testEXTSBRecordDecode() {
    const uint32_t instruction = encodeEXTSB(5, 6, true);
    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::EXTSB);
    assert(decoded.rt == 6);
    assert(decoded.ra == 5);
    assert(decoded.record);
    assert(decoded.supported);
}

int main() {
    testEXTSBDecode();
    testEXTSBRecordDecode();

    std::cout << "All EXTSB decoder tests passed!\n";
    return 0;
}
