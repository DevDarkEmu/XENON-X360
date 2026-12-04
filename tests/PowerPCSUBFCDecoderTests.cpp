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

bool testSUBFCRecognition() {
    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (8u << 1);

    const auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type == Xenon::PowerPCInstructionType::SUBFC);
    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 3);
    CHECK(decoded.ra == 4);
    CHECK(decoded.rb == 5);
    CHECK(decoded.xo == 8);
    CHECK(decoded.record == false);
    CHECK(decoded.supported());

    return true;
}

bool testSUBFCRecordRecognition() {
    const uint32_t instruction =
        (31u << 26) |
        (7u << 21) |
        (8u << 16) |
        (9u << 11) |
        (8u << 1) |
        1u;

    const auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type == Xenon::PowerPCInstructionType::SUBFC);
    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 7);
    CHECK(decoded.ra == 8);
    CHECK(decoded.rb == 9);
    CHECK(decoded.xo == 8);
    CHECK(decoded.record == true);
    CHECK(decoded.supported());

    return true;
}

int main() {
    if (!testSUBFCRecognition()) {
        return 1;
    }

    if (!testSUBFCRecordRecognition()) {
        return 1;
    }

    std::cout << "All SUBFC Decoder Tests Passed!\n";
    return 0;
}
