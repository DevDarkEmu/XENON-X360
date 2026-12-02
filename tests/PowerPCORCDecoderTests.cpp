#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeORC(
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
        (412u << 1) |
        (record ? 1u : 0u);
}

int main() {

    // Teste 1: reconhecimento da instrução ORC.
    {
        const uint32_t instruction = makeORC(3, 5, 4);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.type == PowerPCInstructionType::ORC);
        assert(decoded.opcode == 31);
        assert(decoded.xo == 412);
        assert(decoded.rt == 3);
        assert(decoded.ra == 5);
        assert(decoded.rb == 4);
    }

    // Teste 2: ORC com atualização de CR.
    {
        const uint32_t instruction = makeORC(6, 7, 8, true);

        const DecodedInstruction decoded =
            PowerPCDecoder::decode(instruction);

        assert(decoded.type == PowerPCInstructionType::ORC);
        assert(decoded.record == true);
    }

    return 0;
}
