#include <cstdint>
#include <iostream>

#include "CpuState.h"
#include "PowerPCInterpreter.h"
#include "Memory.h"

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "TEST FAILED: " << #condition \
                      << " (line " << __LINE__ << ")\n"; \
            return false; \
        } \
    } while (0)

// ============================================================
// TESTES BASICOS
// ============================================================

bool testCpuReset() {
    Xenon::CpuState cpu;

    cpu.gpr[1] = 100;
    cpu.pc = 0x1000;
    cpu.lr = 20;

    cpu.reset();

    CHECK(cpu.gpr[1] == 0);
    CHECK(cpu.pc == 0);
    CHECK(cpu.lr == 0);

    return true;
}

bool testAddi() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;

    uint32_t instruction =
        (14u << 26) | (3u << 21) | 42u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 42);
    CHECK(cpu.pc == 0x1004);

    return true;
}

bool testAddiNegative() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 100;
    cpu.pc = 0x2000;

    uint32_t instruction =
        (14u << 26) |
        (5u << 21) |
        (4u << 16) |
        static_cast<uint16_t>(-5);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[5] == 95);
    CHECK(cpu.pc == 0x2004);

    return true;
}

bool testOri() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0xF000;
    cpu.pc = 0x3000;

    uint32_t instruction =
        (24u << 26) |
        (5u << 21) |
        (6u << 16) |
        0x00F0u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0xF0F0);
    CHECK(cpu.pc == 0x3004);

    return true;
}

// ============================================================
// TESTES DE MEMORIA
// ============================================================

bool testMemory() {
    Xenon::Memory memory(16);

    CHECK(memory.size() == 16);

    CHECK(memory.write8(0, 0xAB));
    CHECK(memory.write16(2, 0x1234));
    CHECK(memory.write32(4, 0x89ABCDEF));

    uint8_t value8 = 0;
    uint16_t value16 = 0;
    uint32_t value32 = 0;

    CHECK(memory.read8(0, value8));
    CHECK(memory.read16(2, value16));
    CHECK(memory.read32(4, value32));

    CHECK(value8 == 0xAB);
    CHECK(value16 == 0x1234);
    CHECK(value32 == 0x89ABCDEF);

    CHECK(!memory.write32(14, 0x12345678));
    CHECK(!memory.read32(14, value32));

    return true;
}

bool testLwz() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    CHECK(memory.write32(8, 0x12345678));

    cpu.pc = 0x4000;
    cpu.gpr[5] = 4;

    uint32_t instruction =
        (32u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0x12345678);
    CHECK(cpu.pc == 0x4004);

    return true;
}

bool testStw() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    cpu.pc = 0x5000;
    cpu.gpr[3] = 0x89ABCDEF;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (36u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);

    uint32_t stored = 0;
    CHECK(memory.read32(12, stored));
    CHECK(stored == 0x89ABCDEF);
    CHECK(cpu.pc == 0x5004);

    return true;
}

bool testMemoryAccessError() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(16);

    cpu.pc = 0x6000;
    cpu.gpr[3] = 0x12345678;

    uint32_t instruction =
        (36u << 26) |
        (3u << 21) |
        14u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.pc == 0x6000);

    return true;
}

// ============================================================
// TESTES ARITMETICOS
// ============================================================

bool testAdd() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.pc = 0x7000;

    uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);
    CHECK(cpu.pc == 0x7004);

    return true;
}

bool testSubf() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 30;
    cpu.pc = 0x8000;

    uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (40u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 20);
    CHECK(cpu.pc == 0x8004);

    return true;
}

bool testMullw() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 12;
    cpu.gpr[5] = 10;
    cpu.pc = 0x9000;

    uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (235u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 120);
    CHECK(cpu.pc == 0x9004);

    return true;
}

bool testOr() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0xF000;
    cpu.gpr[7] = 0x00F0;
    cpu.pc = 0xA000;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (444u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0xF0F0);
    CHECK(cpu.pc == 0xA004);

    return true;
}

bool testCmp() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;
    cpu.pc = 0xB000;

    uint32_t instruction =
        (31u << 26) |
        (4u << 16) |
        (5u << 11);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x8);

    cpu.gpr[4] = 30;
    cpu.gpr[5] = 20;

    result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x4);

    cpu.gpr[4] = 20;
    cpu.gpr[5] = 20;

    result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x2);
    CHECK(cpu.pc == 0xB00C);

    return true;
}

bool testSlw() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0x0000000F;
    cpu.gpr[7] = 4;
    cpu.pc = 0xC000;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (24u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0x000000F0);

    cpu.gpr[7] = 32;

    result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0);
    CHECK(cpu.pc == 0xC008);

    return true;
}

bool testSrw() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0x000000F0;
    cpu.gpr[7] = 4;
    cpu.pc = 0xD000;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (536u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0x0000000F);

    cpu.gpr[7] = 32;

    result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0);
    CHECK(cpu.pc == 0xD008);

    return true;
}

bool testAnd() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0xF0F0;
    cpu.gpr[7] = 0x0FF0;
    cpu.pc = 0xE000;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (28u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0x00F0);
    CHECK(cpu.pc == 0xE004);

    return true;
}

bool testXor() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0xF0F0;
    cpu.gpr[7] = 0x0FF0;
    cpu.pc = 0xF000;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (316u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0xFF00);
    CHECK(cpu.pc == 0xF004);

    return true;
}

// ============================================================
// TESTES DE DESVIO
// ============================================================

bool testBranchB() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x1000;

    uint32_t instruction = (18u << 26) | 8u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.pc == 0x1008);

    return true;
}

bool testBranchBC() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x2000;
    cpu.cr = 0x80000000;

    uint32_t instruction =
        (16u << 26) |
        (12u << 21) |
        8u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.pc == 0x2008);

    cpu.pc = 0x3000;
    cpu.cr = 0;

    result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.pc == 0x3004);

    return true;
}

bool testBranchBclr() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x4000;
    cpu.lr = 0x1237;

    uint32_t instruction =
        (19u << 26) |
        (20u << 21) |
        (16u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.pc == 0x1234);

    return true;
}

bool testBranchBcctr() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x5000;
    cpu.ctr = 0x2347;

    uint32_t instruction =
        (19u << 26) |
        (20u << 21) |
        (528u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.pc == 0x2344);
    CHECK(cpu.ctr == 0x2347);

    return true;
}

bool testBranchLink() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x6000;

    uint32_t instruction =
        (18u << 26) |
        8u |
        1u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.pc == 0x6008);
    CHECK(cpu.lr == 0x6004);

    return true;
}

// ============================================================
// TESTES DE CTR E CR
// ============================================================

bool testBranchCtrNonZero() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x7000;
    cpu.ctr = 2;

    uint32_t instruction =
        (16u << 26) |
        (16u << 21) |
        8u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.ctr == 1);
    CHECK(cpu.pc == 0x7008);

    return true;
}

bool testBranchCtrZero() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x8000;
    cpu.ctr = 1;

    uint32_t instruction =
        (16u << 26) |
        (18u << 21) |
        8u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.ctr == 0);
    CHECK(cpu.pc == 0x8008);

    return true;
}

bool testBranchCtrZeroNotTaken() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0x9000;
    cpu.ctr = 2;

    uint32_t instruction =
        (16u << 26) |
        (18u << 21) |
        8u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.ctr == 1);
    CHECK(cpu.pc == 0x9004);

    return true;
}

bool testBranchCrFalse() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0xA000;
    cpu.cr = 0;

    uint32_t instruction =
        (16u << 26) |
        (4u << 21) |
        8u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.pc == 0xA008);

    cpu.pc = 0xB000;
    cpu.cr = 0x80000000;

    result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.pc == 0xB004);

    return true;
}

bool testBranchCombinedCtrCr() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.pc = 0xC000;
    cpu.ctr = 2;
    cpu.cr = 0x80000000;

    uint32_t instruction =
        (16u << 26) |
        (8u << 21) |
        8u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.ctr == 1);
    CHECK(cpu.pc == 0xC008);

    cpu.pc = 0xD000;
    cpu.ctr = 2;
    cpu.cr = 0;

    result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.ctr == 1);
    CHECK(cpu.pc == 0xD004);

    return true;
}

// ============================================================
// TESTES DE ATUALIZACAO DO CR0
// ============================================================

bool testCr0Negative() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[4] = 0xFFFFFFFFFFFFFFFFULL;
    cpu.gpr[5] = 0;
    cpu.pc = 0xE000;
    cpu.cr = 0x01234567;

    uint32_t instruction =
        (31u << 26) |
        (3u << 21) |
        (4u << 16) |
        (5u << 11) |
        (266u << 1) |
        1u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0xFFFFFFFFFFFFFFFFULL);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x8);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0xE004);

    return true;
}

bool testCr0Positive() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0x10;
    cpu.gpr[7] = 0x01;
    cpu.pc = 0xF000;
    cpu.cr = 0x01234567;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (444u << 1) |
        1u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0x11);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x4);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0xF004);

    return true;
}

bool testCr0Zero() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0xF0;
    cpu.gpr[7] = 0x0F;
    cpu.pc = 0x10000;
    cpu.cr = 0x01234567;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (28u << 1) |
        1u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x2);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0x10004);

    return true;
}

bool testCr0SummaryOverflow() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 1;
    cpu.gpr[7] = 0;
    cpu.xer = 0x80000000u;
    cpu.pc = 0x11000;
    cpu.cr = 0x01234567;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (444u << 1) |
        1u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 1);
    CHECK(((cpu.cr >> 28) & 0xF) == 0x5);
    CHECK((cpu.cr & 0x0FFFFFFFu) == 0x01234567);
    CHECK(cpu.pc == 0x11004);

    return true;
}

bool testCr0WithoutRecord() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.gpr[5] = 0xF0;
    cpu.gpr[7] = 0x0F;
    cpu.cr = 0xA1234567;
    cpu.pc = 0x12000;

    uint32_t instruction =
        (31u << 26) |
        (5u << 21) |
        (6u << 16) |
        (7u << 11) |
        (28u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0);
    CHECK(cpu.cr == 0xA1234567);
    CHECK(cpu.pc == 0x12004);

    return true;
}

// ============================================================
// TESTES LBZ, LHZ, STB E STH
// ============================================================

bool testLbz() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    CHECK(memory.write8(12, 0xAB));

    cpu.pc = 0x13000;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (34u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0xAB);
    CHECK(cpu.pc == 0x13004);

    return true;
}

bool testLhz() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    CHECK(memory.write16(12, 0xABCD));

    cpu.pc = 0x14000;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (40u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0xABCD);
    CHECK(cpu.pc == 0x14004);

    return true;
}

bool testStb() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    cpu.pc = 0x15000;
    cpu.gpr[3] = 0x123456AB;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (38u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);

    uint8_t stored = 0;

    CHECK(memory.read8(12, stored));
    CHECK(stored == 0xAB);
    CHECK(cpu.pc == 0x15004);

    return true;
}

bool testSth() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    cpu.pc = 0x16000;
    cpu.gpr[3] = 0x1234ABCD;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (44u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);

    uint16_t stored = 0;

    CHECK(memory.read16(12, stored));
    CHECK(stored == 0xABCD);
    CHECK(cpu.pc == 0x16004);

    return true;
}

bool testLbzMemoryAccessError() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(16);

    cpu.pc = 0x17000;

    uint32_t instruction =
        (34u << 26) |
        (3u << 21) |
        16u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.pc == 0x17000);

    return true;
}

bool testSthMemoryAccessError() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(16);

    cpu.pc = 0x18000;
    cpu.gpr[3] = 0xABCD;

    uint32_t instruction =
        (44u << 26) |
        (3u << 21) |
        15u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.pc == 0x18000);

    return true;
}

// ============================================================
// TESTES LBZU, LHZU, STBU E STHU
// ============================================================

bool testLbzu() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    CHECK(memory.write8(12, 0xAB));

    cpu.pc = 0x19000;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (35u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0xAB);
    CHECK(cpu.gpr[5] == 12);
    CHECK(cpu.pc == 0x19004);

    return true;
}

bool testLhzu() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    CHECK(memory.write16(12, 0xABCD));

    cpu.pc = 0x1A000;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (41u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[6] == 0xABCD);
    CHECK(cpu.gpr[5] == 12);
    CHECK(cpu.pc == 0x1A004);

    return true;
}

bool testStbu() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    cpu.pc = 0x1B000;
    cpu.gpr[3] = 0x123456AB;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (39u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);

    uint8_t stored = 0;

    CHECK(memory.read8(12, stored));
    CHECK(stored == 0xAB);
    CHECK(cpu.gpr[5] == 12);
    CHECK(cpu.pc == 0x1B004);

    return true;
}

bool testSthu() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(64);

    cpu.pc = 0x1C000;
    cpu.gpr[3] = 0x1234ABCD;
    cpu.gpr[5] = 8;

    uint32_t instruction =
        (45u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);

    uint16_t stored = 0;

    CHECK(memory.read16(12, stored));
    CHECK(stored == 0xABCD);
    CHECK(cpu.gpr[5] == 12);
    CHECK(cpu.pc == 0x1C004);

    return true;
}

// ============================================================
// TESTES DE ERRO DE MEMORIA DAS INSTRUCOES UPDATE
// ============================================================

bool testLbzuMemoryAccessError() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(16);

    cpu.pc = 0x1D000;
    cpu.gpr[5] = 12;

    uint32_t instruction =
        (35u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.gpr[5] == 12);
    CHECK(cpu.pc == 0x1D000);

    return true;
}

bool testLhzuMemoryAccessError() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(16);

    cpu.pc = 0x1E000;
    cpu.gpr[5] = 12;

    uint32_t instruction =
        (41u << 26) |
        (6u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.gpr[5] == 12);
    CHECK(cpu.pc == 0x1E000);

    return true;
}

bool testStbuMemoryAccessError() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(16);

    cpu.pc = 0x1F000;
    cpu.gpr[3] = 0xAB;
    cpu.gpr[5] = 12;

    uint32_t instruction =
        (39u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.gpr[5] == 12);
    CHECK(cpu.pc == 0x1F000);

    return true;
}

bool testSthuMemoryAccessError() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(16);

    cpu.pc = 0x20000;
    cpu.gpr[3] = 0xABCD;
    cpu.gpr[5] = 12;

    uint32_t instruction =
        (45u << 26) |
        (3u << 21) |
        (5u << 16) |
        4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.gpr[5] == 12);
    CHECK(cpu.pc == 0x20000);

    return true;
}

// ============================================================
// EXECUCAO DOS 46 TESTES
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

    RUN_TEST(testCpuReset, "CPU Reset");
    RUN_TEST(testAddi, "PowerPC ADDI");
    RUN_TEST(testAddiNegative, "PowerPC ADDI Negative");
    RUN_TEST(testOri, "PowerPC ORI");

    RUN_TEST(testMemory, "Memory");
    RUN_TEST(testLwz, "PowerPC LWZ");
    RUN_TEST(testStw, "PowerPC STW");
    RUN_TEST(testMemoryAccessError, "Memory Access Error");

    RUN_TEST(testAdd, "PowerPC ADD");
    RUN_TEST(testSubf, "PowerPC SUBF");
    RUN_TEST(testMullw, "PowerPC MULLW");
    RUN_TEST(testOr, "PowerPC OR");
    RUN_TEST(testCmp, "PowerPC CMP");
    RUN_TEST(testSlw, "PowerPC SLW");
    RUN_TEST(testSrw, "PowerPC SRW");
    RUN_TEST(testAnd, "PowerPC AND");
    RUN_TEST(testXor, "PowerPC XOR");

    RUN_TEST(testBranchB, "PowerPC B");
    RUN_TEST(testBranchBC, "PowerPC BC");
    RUN_TEST(testBranchBclr, "PowerPC BCLR");
    RUN_TEST(testBranchBcctr, "PowerPC BCCTR");
    RUN_TEST(testBranchLink, "PowerPC Branch Link");

    RUN_TEST(testBranchCtrNonZero, "Branch CTR Non-Zero");
    RUN_TEST(testBranchCtrZero, "Branch CTR Zero");
    RUN_TEST(testBranchCtrZeroNotTaken, "Branch CTR Zero Not Taken");
    RUN_TEST(testBranchCrFalse, "Branch CR False");
    RUN_TEST(testBranchCombinedCtrCr, "Branch Combined CTR and CR");

    RUN_TEST(testCr0Negative, "CR0 Negative");
    RUN_TEST(testCr0Positive, "CR0 Positive");
    RUN_TEST(testCr0Zero, "CR0 Zero");
    RUN_TEST(testCr0SummaryOverflow, "CR0 Summary Overflow");
    RUN_TEST(testCr0WithoutRecord, "CR0 Without Record");

    RUN_TEST(testLbz, "PowerPC LBZ");
    RUN_TEST(testLhz, "PowerPC LHZ");
    RUN_TEST(testStb, "PowerPC STB");
    RUN_TEST(testSth, "PowerPC STH");
    RUN_TEST(testLbzMemoryAccessError, "LBZ Memory Access Error");
    RUN_TEST(testSthMemoryAccessError, "STH Memory Access Error");

    RUN_TEST(testLbzu, "PowerPC LBZU");
    RUN_TEST(testLhzu, "PowerPC LHZU");
    RUN_TEST(testStbu, "PowerPC STBU");
    RUN_TEST(testSthu, "PowerPC STHU");

    RUN_TEST(testLbzuMemoryAccessError, "LBZU Memory Access Error");
    RUN_TEST(testLhzuMemoryAccessError, "LHZU Memory Access Error");
    RUN_TEST(testStbuMemoryAccessError, "STBU Memory Access Error");
    RUN_TEST(testSthuMemoryAccessError, "STHU Memory Access Error");

    std::cout << "\nAll " << passed
              << " tests passed successfully!\n";

    return 0;
}
