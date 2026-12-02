#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    // SRW r3, r4, r5
    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (536u << 1);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::SRW);
    assert(decoded.opcode == 31);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.rb == 5);
    assert(decoded.xo == 536);
    assert(decoded.supported());

    // SRW com o bit Rc ativado
    const uint32_t recordInstruction =
        instruction | 1u;

    const DecodedInstruction recordDecoded =
        PowerPCDecoder::decode(recordInstruction);

    assert(recordDecoded.type == PowerPCInstructionType::SRW);
    assert(recordDecoded.record);

    std::cout << "SRW Decoder Tests passed!\n";

    return 0;
}
