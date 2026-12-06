#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeLWZU(
    uint8_t destination,
    uint8_t base,
    int16_t displacement
) {
    return (33u << 26) |
           (static_cast<uint32_t>(destination) << 21) |
           (static_cast<uint32_t>(base) << 16) |
           static_cast<uint16_t>(displacement);
}

static void testLWZUDecode() {
    const uint32_t instruction = encodeLWZU(3, 4, 16);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LWZU);
    assert(decoded.opcode == 33);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.immediate == 16);
    assert(decoded.supported);
}

static void testLWZUNegativeDisplacement() {
    const uint32_t instruction = encodeLWZU(5, 6, -16);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LWZU);
    assert(decoded.rt == 5);
    assert(decoded.ra == 6);
    assert(decoded.immediate == -16);
    assert(decoded.supported);
}

static void testLWZUZeroDisplacement() {
    const uint32_t instruction = encodeLWZU(7, 8, 0);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LWZU);
    assert(decoded.rt == 7);
    assert(decoded.ra == 8);
    assert(decoded.immediate == 0);
}

int main() {
    testLWZUDecode();
    testLWZUNegativeDisplacement();
    testLWZUZeroDisplacement();

    std::cout << "All LWZU decoder tests passed!\n";

    return 0;
}
