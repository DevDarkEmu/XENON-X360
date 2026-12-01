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
// TESTE ADDI
// ============================================================

bool testDecodeAddi() {
    uint32_t instruction =
        (14u << 26) |
        (3u << 21) |
        (4u << 16) |
        42u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::ADDI);

    CHECK(decoded.opcode == 14);
    CHECK(decoded.rt == 3);
    CHECK(decoded.ra == 4);
    CHECK(decoded.immediate == 42);
    CHECK(decoded.supported());

    return true;
}

// ============================================================
// TESTE ORI
// ============================================================

bool testDecodeOri() {
    uint32_t instruction =
        (24u << 26) |
        (5u << 21) |
        (6u << 16) |
        0x00F0u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::ORI);

    CHECK(decoded.rt == 5);
    CHECK(decoded.ra == 6);
    CHECK(decoded.immediate == 0x00F0);

    return true;
}

// ============================================================
// TESTE B
// ============================================================

bool testDecodeBranchB() {
    uint32_t instruction =
        (18u << 26) | 8u | 1u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::B);

    CHECK(decoded.branchDisplacement == 8);
    CHECK(decoded.link);
    CHECK(!decoded.absolute);

    return true;
}

// ============================================================
// TESTE BC
// ============================================================

bool testDecodeBranchBC() {
    uint32_t instruction =
        (16u << 26) |
        (12u << 21) |
        (3u << 16) |
        8u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::BC);

    CHECK(decoded.bo == 12);
    CHECK(decoded.bi == 3);
    CHECK(decoded.branchDisplacement == 8);

    return true;
}

// ============================================================
// TESTE BCLR
// ============================================================

bool testDecodeBclr() {
    uint32_t instruction =
        (19u << 26) |
        (20u << 21) |
        (16u << 1);

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::BCLR);

    CHECK(decoded.xo == 16);
    CHECK(decoded.bo == 20);

    return true;
}

// ============================================================
// TESTE BCCTR
// ============================================================

bool testDecodeBcctr() {
    uint32_t instruction =
        (19u << 26) |
        (20u << 21) |
        (528u << 1);

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::BCCTR);

    CHECK(decoded.xo == 528);

    return true;
}

// ============================================================
// TESTE ADD
// ============================================================

bool testDecodeAdd() {
    uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1);

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::ADD);

    CHECK(decoded.xo == 266);
    CHECK(decoded.rt == 3);
    CHECK(decoded.ra == 4);
    CHECK(decoded.rb == 5);

    return true;
}

// ============================================================
// TESTE CMP
// ============================================================

bool testDecodeCmp() {
    uint32_t instruction =
        (31u << 26) |
        (4u << 16) |
        (5u << 11);

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::CMP);

    CHECK(decoded.xo == 0);
    CHECK(decoded.ra == 4);
    CHECK(decoded.rb == 5);

    return true;
}

// ============================================================
// TESTES DE MEMORIA
// ============================================================

bool testDecodeLwz() {
    uint32_t instruction =
        (32u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::LWZ);

    CHECK(decoded.rt == 6);
    CHECK(decoded.ra == 5);

    return true;
}

bool testDecodeLbzu() {
    uint32_t instruction =
        (35u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::LBZU);

    return true;
}

bool testDecodeLhzu() {
    uint32_t instruction =
        (41u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::LHZU);

    return true;
}

bool testDecodeStbu() {
    uint32_t instruction =
        (39u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::STBU);

    return true;
}

bool testDecodeSthu() {
    uint32_t instruction =
        (45u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::STHU);

    return true;
}

// ============================================================
// TESTE DE INSTRUCAO DESCONHECIDA
// ============================================================

bool testDecodeUnknown() {
    uint32_t instruction =
        (63u << 26);

    auto decoded =
        Xenon::PowerPCDecoder::decode(instruction);

    CHECK(decoded.type ==
        Xenon::PowerPCInstructionType::Unknown);

    CHECK(!decoded.supported());

    return true;
}

// ============================================================
// EXECUCAO DOS TESTES
// ============================================================

int main() {
    int passed = 0;

#define RUN_TEST(function, name) \
    do { \
        if (function()) { \
            std::cout << "[PASS] " << name << "\n"; \
            passed++; \
        } else { \
            return 1; \
        } \
    } while (0)

    RUN_TEST(testDecodeAddi, "Decoder ADDI");
    RUN_TEST(testDecodeOri, "Decoder ORI");

    RUN_TEST(testDecodeBranchB, "Decoder B");
    RUN_TEST(testDecodeBranchBC, "Decoder BC");
    RUN_TEST(testDecodeBclr, "Decoder BCLR");
    RUN_TEST(testDecodeBcctr, "Decoder BCCTR");

    RUN_TEST(testDecodeAdd, "Decoder ADD");
    RUN_TEST(testDecodeCmp, "Decoder CMP");

    RUN_TEST(testDecodeLwz, "Decoder LWZ");
    RUN_TEST(testDecodeLbzu, "Decoder LBZU");
    RUN_TEST(testDecodeLhzu, "Decoder LHZU");
    RUN_TEST(testDecodeStbu, "Decoder STBU");
    RUN_TEST(testDecodeSthu, "Decoder STHU");

    RUN_TEST(testDecodeUnknown, "Decoder Unknown");

    std::cout << "\nAll " << passed
              << " decoder tests passed successfully!\n";

    return 0;
}
