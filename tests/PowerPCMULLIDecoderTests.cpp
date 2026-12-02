#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    // MULLI r3, r4, 10
    const uint32_t instruction =
        (7u << 26) |
        (3u << 21) |
        (4u << 16) |
        10u;

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::MULLI);
    assert(decoded.opcode == 7);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.immediate == 10);
    assert(decoded.supported());

    // MULLI com imediato negativo: -5
    const uint32_t negativeInstruction =
        (7u << 26) |
        (5u << 21) |
        (6u << 16) |
        0xFFFBu;

    const DecodedInstruction negativeDecoded =
        PowerPCDecoder::decode(negativeInstruction);

    assert(negativeDecoded.type == PowerPCInstructionType::MULLI);
    assert(negativeDecoded.rt == 5);
    assert(negativeDecoded.ra == 6);
    assert(negativeDecoded.immediate == -5);

    std::cout << "MULLI Decoder Tests passed!\n";

    return 0;
}
