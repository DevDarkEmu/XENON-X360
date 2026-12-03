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

// ============================================================
// TESTE 1: RECONHECIMENTO ADDC
// ============================================================

bool testADDCRecognition() {

    const uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (10u << 1);

    const auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
          Xenon::PowerPCInstructionType::ADDC);

    CHECK(decoded.opcode == 31);
    CHECK(decoded.rt == 3);
    CHECK(decoded.ra == 4);
    CHECK(decoded.rb == 5);
    CHECK(decoded.xo == 10);
    CHECK(decoded.record == false);
    CHECK(decoded.supported());

    return true;
}

// ============================================================
// TESTE 2: ADDC COM RECORD
// ============================================================

bool testADDCRecordRecognition() {

    const uint32_t instruction =
        (31u << 26) |
        (6u << 21) |
        (7u << 16) |
        (8u << 11) |
        (10u << 1) |
        1u;

    const auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
          Xenon::PowerPCInstructionType::ADDC);

    CHECK(decoded.rt == 6);
    CHECK(decoded.ra == 7);
    CHECK(decoded.rb == 8);
    CHECK(decoded.xo == 10);
    CHECK(decoded.record == true);
    CHECK(decoded.supported());

    return true;
}

// ============================================================
// MAIN
// ============================================================

int main() {

    int passed = 0;
    int failed = 0;

    if (testADDCRecognition()) {
        std::cout << "[PASS] ADDC Recognition\n";
        passed++;
    } else {
        std::cout << "[FAIL] ADDC Recognition\n";
        failed++;
    }

    if (testADDCRecordRecognition()) {
        std::cout << "[PASS] ADDC Record Recognition\n";
        passed++;
    } else {
        std::cout << "[FAIL] ADDC Record Recognition\n";
        failed++;
    }

    std::cout << "\nADDC Decoder Tests: "
              << passed << " passed, "
              << failed << " failed\n";

    return failed == 0 ? 0 : 1;
}
