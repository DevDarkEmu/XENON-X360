#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>
#include <iostream>

using namespace Xenon;

static uint32_t encodeDIVD(
    uint8_t rt,
    uint8_t ra,
    uint8_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (static_cast<uint32_t>(rt) << 21) |
        (static_cast<uint32_t>(ra) << 16) |
        (static_cast<uint32_t>(rb) << 11) |
        (489u << 1) |
        (record ? 1u : 0u);
}

int main() {

    // Teste 1: reconhecimento de DIVD
    {
        const uint32_t instruction =
            encodeDIVD(3, 4, 5);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.type == PowerPCInstructionType::DIVD);
        assert(decoded.opcode == 31);
        assert(decoded.xo == 489);
        assert(decoded.rt == 3);
        assert(decoded.ra == 4);
        assert(decoded.rb == 5);
        assert(decoded.supported);
    }

    // Teste 2: reconhecimento com Record habilitado
    {
        const uint32_t instruction =
            encodeDIVD(6, 7, 8, true);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.type == PowerPCInstructionType::DIVD);
        assert(decoded.record);
        assert(decoded.supported);
    }

    // Teste 3: reconhecimento com Record desabilitado
    {
        const uint32_t instruction =
            encodeDIVD(9, 10, 11, false);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.type == PowerPCInstructionType::DIVD);
        assert(!decoded.record);
    }

    std::cout << "DIVD Decoder Tests Passed!" << std::endl;

    return 0;
}
