#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    // DIVWU r3, r4, r5
    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (459u << 1);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::DIVWU);
    assert(decoded.opcode == 31);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.rb == 5);
    assert(decoded.xo == 459);
    assert(decoded.supported());

    // DIVWU com o bit Rc ativado
    const uint32_t recordInstruction =
        instruction | 1u;

    const DecodedInstruction recordDecoded =
        PowerPCDecoder::decode(recordInstruction);

    assert(recordDecoded.type == PowerPCInstructionType::DIVWU);
    assert(recordDecoded.record);

    std::cout << "DIVWU Decoder Tests passed!\n";

    return 0;
}
