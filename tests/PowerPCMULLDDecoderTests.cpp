#include <cstdint>
#include <iostream>

#include "PowerPCDecoder.h"

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "TEST FAILED: " << #condition \
                      << " (line " << __LINE__ << ")\n"; \
            return false; \
        } \
    } while (0)

bool testMULLDDecode() {
    const uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (3u << 16) |
        (4u << 11) |
        (233u << 1);

    const Xenon::DecodedInstruction decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
          Xenon::PowerPCInstructionType::MULLD);

    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 5);
    CHECK(decoded.ra == 3);
    CHECK(decoded.rb == 4);
    CHECK(decoded.xo == 233);
    CHECK(decoded.record == false);
    CHECK(decoded.supported);

    return true;
}

int main() {
    if (!testMULLDDecode()) {
        return 1;
    }

    std::cout << "MULLD Decoder Test PASSED\n";
    return 0;
}
