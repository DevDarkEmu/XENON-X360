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

bool testADDZERecognition() {
    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (202u << 1);

    const Xenon::DecodedInstruction decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type == Xenon::PowerPCInstructionType::ADDZE);
    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 3);
    CHECK(decoded.ra == 4);
    CHECK(decoded.xo == 202);
    CHECK(decoded.record == false);
    CHECK(decoded.supported());

    return true;
}

bool testADDEZRecordRecognition() {
    const uint32_t instruction =
        (31u << 26) |
        (7u << 21) |
        (8u << 16) |
        (202u << 1) |
        1u;

    const Xenon::DecodedInstruction decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type == Xenon::PowerPCInstructionType::ADDZE);
    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 7);
    CHECK(decoded.ra == 8);
    CHECK(decoded.xo == 202);
    CHECK(decoded.record == true);
    CHECK(decoded.supported());

    return true;
}

int main() {

    if (!testADDZERecognition()) {
        return 1;
    }

    if (!testADDEZRecordRecognition()) {
        return 1;
    }

    std::cout << "All ADDZE decoder tests passed!\n";

    return 0;
}
