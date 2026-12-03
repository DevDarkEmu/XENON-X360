#include "PowerPCDecoder.h"

#include <cassert>
#include <cstdint>

using namespace Xenon;

static uint32_t makeANDC(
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
        (60u << 1) |
        (record ? 1u : 0u);
}

int main() {

    // Teste 1: reconhecimento da instrução ANDC.
    DecodedInstruction decoded =
        PowerPCDecoder::decode(
            makeANDC(7, 10, 12)
        );

    assert(decoded.type == PowerPCInstructionType::ANDC);
    assert(decoded.supported());

    // Teste 2: opcode correto.
    assert(decoded.opcode == 31);

    // Teste 3: registrador de origem.
    assert(decoded.rt == 7);

    // Teste 4: registrador de destino.
    assert(decoded.ra == 10);

    // Teste 5: segundo registrador de origem.
    assert(decoded.rb == 12);

    // Teste 6: XO correto.
    assert(decoded.xo == 60);

    // Teste 7: Rc desativado.
    assert(decoded.record == false);

    // Teste 8: Rc ativado.
    decoded = PowerPCDecoder::decode(
        makeANDC(7, 10, 12, true)
    );

    assert(decoded.type == PowerPCInstructionType::ANDC);
    assert(decoded.record == true);

    return 0;
}
