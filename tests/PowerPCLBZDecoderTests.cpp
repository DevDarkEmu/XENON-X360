#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeLBZ(
    uint8_t destination,
    uint8_t base,
    int16_t displacement
) {
    return (34u << 26) |
           (static_cast<uint32_t>(destination) << 21) |
           (static_cast<uint32_t>(base) << 16) |
           static_cast<uint16_t>(displacement);
}

static void testLBZDecode() {
    const uint32_t instruction = encodeLBZ(3, 4, 16);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LBZ);
    assert(decoded.opcode == 34);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.immediate == 16);
    assert(decoded.supported);
}

static void testLBZNegativeDisplacement() {
    const uint32_t instruction = encodeLBZ(5, 6, -16);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LBZ);
    assert(decoded.rt == 5);
    assert(decoded.ra == 6);
    assert(decoded.immediate == -16);
    assert(decoded.supported);
}

static void testLBZZeroDisplacement() {
    const uint32_t instruction = encodeLBZ(7, 8, 0);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LBZ);
    assert(decoded.rt == 7);
    assert(decoded.ra == 8);
    assert(decoded.immediate == 0);
}

int main() {
    testLBZDecode();
    testLBZNegativeDisplacement();
    testLBZZeroDisplacement();

    std::cout << "All LBZ decoder tests passed!\n";

    return 0;
}
