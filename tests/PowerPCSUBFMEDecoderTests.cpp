#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

int main() {

    // SUBFME sem atualização do CR.
    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (232u << 1);

    const DecodedInstruction decoded =
        PowerPCDecoder::decode(instruction);

    assert(decoded.type == PowerPCInstructionType::SUBFME);
    assert(decoded.opcode == 31);
    assert(decoded.rt == 3);
    assert(decoded.ra == 4);
    assert(decoded.xo == 232);
    assert(decoded.record == false);
    assert(decoded.supported);

    // SUBFME com atualização do CR.
    const uint32_t recordInstruction =
        instruction | 1u;

    const DecodedInstruction recordDecoded =
        PowerPCDecoder::decode(recordInstruction);

    assert(recordDecoded.type == PowerPCInstructionType::SUBFME);
    assert(recordDecoded.record);
    assert(recordDecoded.supported);

    std::cout << "SUBFME Decoder Tests Passed!" << std::endl;

    return 0;
}
