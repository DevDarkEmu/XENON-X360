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

bool testMULHWDecode() {

    const uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (3u << 16) |
        (4u << 11) |
        (75u << 1);

    const Xenon::DecodedInstruction decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(
        decoded.type ==
        Xenon::PowerPCInstructionType::MULHW
    );

    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 5);
    CHECK(decoded.ra == 3);
    CHECK(decoded.rb == 4);
    CHECK(decoded.xo == 75);
    CHECK(decoded.record == false);
    CHECK(decoded.supported());

    return true;
}

bool testMULHWRecordDecode() {

    const uint32_t instruction =
        (31u << 26) |
        (7u << 21) |
        (2u << 16) |
        (6u << 11) |
        (75u << 1) |
        1u;

    const Xenon::DecodedInstruction decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(
        decoded.type ==
        Xenon::PowerPCInstructionType::MULHW
    );

    CHECK(decoded.rt == 7);
    CHECK(decoded.ra == 2);
    CHECK(decoded.rb == 6);
    CHECK(decoded.record == true);

    return true;
}

int main() {

    if (!testMULHWDecode()) {
        return 1;
    }

    if (!testMULHWRecordDecode()) {
        return 1;
    }

    std::cout << "MULHW Decoder Tests PASSED\n";

    return 0;
}
