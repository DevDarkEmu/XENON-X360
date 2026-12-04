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

uint32_t makeSUBFE(
    uint32_t rt,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return (31u << 26) |
           (rt << 21) |
           (ra << 16) |
           (rb << 11) |
           (136u << 1) |
           (record ? 1u : 0u);
}

bool testSUBFERecognition() {
    const uint32_t instruction =
        makeSUBFE(3, 4, 5);

    const auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type == Xenon::PowerPCInstructionType::SUBFE);
    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 3);
    CHECK(decoded.ra == 4);
    CHECK(decoded.rb == 5);
    CHECK(decoded.xo == 136);
    CHECK(decoded.record == false);
    CHECK(decoded.supported());

    return true;
}

bool testSUBFERecordRecognition() {
    const uint32_t instruction =
        makeSUBFE(7, 8, 9, true);

    const auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type == Xenon::PowerPCInstructionType::SUBFE);
    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 7);
    CHECK(decoded.ra == 8);
    CHECK(decoded.rb == 9);
    CHECK(decoded.xo == 136);
    CHECK(decoded.record == true);
    CHECK(decoded.supported());

    return true;
}

int main() {
    int passed = 0;

    if (testSUBFERecognition()) {
        ++passed;
        std::cout << "[PASS] SUBFE Recognition\n";
    }

    if (testSUBFERecordRecognition()) {
        ++passed;
        std::cout << "[PASS] SUBFE Record Recognition\n";
    }

    std::cout << "\nSUBFE Decoder Tests: "
              << passed << "/2 passed\n";

    return passed == 2 ? 0 : 1;
}
