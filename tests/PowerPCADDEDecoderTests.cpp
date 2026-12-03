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

namespace {

uint32_t makeADDE(
    uint32_t rt,
    uint32_t ra,
    uint32_t rb,
    bool record = false
) {
    return
        (31u << 26) |
        (rt << 21) |
        (ra << 16) |
        (rb << 11) |
        (138u << 1) |
        (record ? 1u : 0u);
}

bool testADDERecognition() {
    const uint32_t instruction =
        makeADDE(3, 4, 5);

    const Xenon::DecodedInstruction decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type == Xenon::PowerPCInstructionType::ADDE);
    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 3);
    CHECK(decoded.ra == 4);
    CHECK(decoded.rb == 5);
    CHECK(decoded.xo == 138);
    CHECK(decoded.record == false);
    CHECK(decoded.supported());

    return true;
}

bool testADDERecordRecognition() {
    const uint32_t instruction =
        makeADDE(7, 8, 9, true);

    const Xenon::DecodedInstruction decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type == Xenon::PowerPCInstructionType::ADDE);
    CHECK(decoded.rt == 7);
    CHECK(decoded.ra == 8);
    CHECK(decoded.rb == 9);
    CHECK(decoded.xo == 138);
    CHECK(decoded.record == true);
    CHECK(decoded.supported());

    return true;
}

}

int main() {
    int passed = 0;
    int failed = 0;

    if (testADDERecognition()) {
        std::cout << "[PASS] ADDE Recognition\n";
        passed++;
    } else {
        std::cout << "[FAIL] ADDE Recognition\n";
        failed++;
    }

    if (testADDERecordRecognition()) {
        std::cout << "[PASS] ADDE Record Recognition\n";
        passed++;
    } else {
        std::cout << "[FAIL] ADDE Record Recognition\n";
        failed++;
    }

    std::cout << "\nADDE Decoder Tests: "
              << passed << " passed, "
              << failed << " failed\n";

    return failed == 0 ? 0 : 1;
}
