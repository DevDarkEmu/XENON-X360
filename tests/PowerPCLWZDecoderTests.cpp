#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeLWZ(
    uint8_t destination,
    uint8_t base,
    int16_t displacement
) {
    return (32u << 26) |
           (static_cast<uint32_t>(destination) << 21) |
           (static_cast<uint32_t>(base) << 16) |
           static_cast<uint16_t>(displacement);
}

static void testLWZDecode() {
    const uint32_t instruction = encodeLWZ(3, 4, 16);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LWZ);
    assert(decoded.opcode == 32);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.immediate == 16);
    assert(decoded.supported);
}

static void testLWZNegativeDisplacement() {
    const uint32_t instruction = encodeLWZ(5, 6, -16);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LWZ);
    assert(decoded.rt == 5);
    assert(decoded.ra == 6);
    assert(decoded.immediate == -16);
    assert(decoded.supported);
}

static void testLWZZeroDisplacement() {
    const uint32_t instruction = encodeLWZ(7, 0, 0);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::LWZ);
    assert(decoded.rt == 7);
    assert(decoded.ra == 0);
    assert(decoded.immediate == 0);
}

int main() {
    testLWZDecode();
    testLWZNegativeDisplacement();
    testLWZZeroDisplacement();

    std::cout << "All LWZ decoder tests passed!\n";
    return 0;
}
