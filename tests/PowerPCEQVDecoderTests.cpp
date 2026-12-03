#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeEQV(
    uint32_t rs,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (rs << 21) |
        (ra << 16) |
        (rb << 11) |
        (284u << 1) |
        (record ? 1u : 0u);
}

int main() {

    // Teste 1: reconhecimento do EQV.
    {
        const uint32_t instruction =
            makeEQV(3, 5, 4);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.type == PowerPCInstructionType::EQV);
        assert(decoded.opcode == 31);
        assert(decoded.xo == 284);
    }

    // Teste 2: registradores.
    {
        const uint32_t instruction =
            makeEQV(7, 10, 12);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.rt == 7);
        assert(decoded.ra == 10);
        assert(decoded.rb == 12);
    }

    // Teste 3: bit Record desativado.
    {
        const uint32_t instruction =
            makeEQV(3, 5, 4, false);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.record == false);
    }

    // Teste 4: bit Record ativado.
    {
        const uint32_t instruction =
            makeEQV(3, 5, 4, true);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.record == true);
    }

    return 0;
}
