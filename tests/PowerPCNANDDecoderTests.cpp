#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    // NAND r3, r4, r5
    const uint32_t instruction =
        (31u << 26) |
        (4u << 21) |
        (3u << 16) |
        (5u << 11) |
        (476u << 1);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::NAND);
    assert(decoded.opcode == 31);
    assert(decoded.xo == 476);
    assert(decoded.rt == 4);
    assert(decoded.ra == 3);
    assert(decoded.rb == 5);
    assert(decoded.supported());

    std::cout << "NAND Decoder Tests passed!\n";

    return 0;
}
