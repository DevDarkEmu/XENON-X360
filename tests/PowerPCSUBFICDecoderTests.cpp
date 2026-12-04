#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    // SUBFIC: RT = 3, RA = 4, immediate = 10
    const uint32_t instruction =
        (8u << 26) |
        (3u << 21) |
        (4u << 16) |
        10u;

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::SUBFIC);
    assert(decoded.opcode == 8);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.immediate == 10);
    assert(decoded.record == false);
    assert(decoded.supported);

    // Teste com imediato negativo (-5)
    const uint32_t negativeInstruction =
        (8u << 26) |
        (5u << 21) |
        (6u << 16) |
        0xFFFBu;

    const DecodedInstruction negativeDecoded =
        PowerPCDecoder::decode(negativeInstruction);

    assert(negativeDecoded.type == PowerPCInstructionType::SUBFIC);
    assert(negativeDecoded.opcode == 8);
    assert(negativeDecoded.rt == 5);
    assert(negativeDecoded.ra == 6);
    assert(negativeDecoded.immediate == -5);
    assert(negativeDecoded.record == false);
    assert(negativeDecoded.supported);

    std::cout << "SUBFIC Decoder Tests Passed!" << std::endl;

    return 0;
}
