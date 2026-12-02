#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    // SRAWI r3, r4, 5
    const uint32_t instruction =
        (31u << 26) |
        (4u << 21) |
        (3u << 16) |
        (5u << 11) |
        (824u << 1);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::SRAWI);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 824);

    assert(decoded.rt == 4);
    assert(decoded.ra == 3);
    assert(decoded.rb == 5);

    assert(decoded.supported());

    std::cout << "SRAWI Decoder Tests passed!\n";

    return 0;
}
