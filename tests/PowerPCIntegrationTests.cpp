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

bool testADDIIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    uint32_t instruction =
        (14u << 26) | (3u << 21) | 10u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 10);
    CHECK(cpu.pc == 4);

    return true;
}

bool testADDIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[4] = 10;
    cpu.gpr[5] = 20;

    uint32_t instruction =
        (31u << 26) | (3u << 21) |
        (4u << 16) | (5u << 11) |
        (266u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 30);

    return true;
}

bool testLWZIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;

    CHECK(memory.write32(100, 0x12345678));

    uint32_t instruction =
        (32u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0x12345678);

    return true;
}

bool testSTWIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;
    cpu.gpr[3] = 0x12345678;

    uint32_t instruction =
        (36u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    uint32_t value = 0;

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(memory.read32(100, value));
    CHECK(value == 0x12345678);

    return true;
}

bool testUnknownInstructionIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    uint32_t instruction = 0xFFFFFFFF;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::UnsupportedInstruction);

    return true;
}

bool testORIIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[4] = 0x12340000;

    // RS = r4 (origem), RA = r3 (destino)
    uint32_t instruction =
        (24u << 26) | (4u << 21) |
        (3u << 16) | 0x5678u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0x12345678);

    return true;
}

bool testSUBFIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();
    cpu.gpr[4] = 10;
    cpu.gpr[5] = 30;

    uint32_t instruction =
        (31u << 26) | (3u << 21) |
        (4u << 16) | (5u << 11) |
        (40u << 1);

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 20);

    return true;
}

bool testLBZIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;

    CHECK(memory.write8(100, 0xAB));

    uint32_t instruction =
        (34u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0xAB);

    return true;
}

bool testSTBIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;
    cpu.gpr[3] = 0xAB;

    uint32_t instruction =
        (38u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    uint8_t value = 0;

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(memory.read8(100, value));
    CHECK(value == 0xAB);

    return true;
}

bool testBranchIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;

    cpu.reset();

    uint32_t instruction =
        (18u << 26) | 0x100u;

    auto result = interpreter.execute(cpu, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);

    return true;
}

bool testLHZIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;

    CHECK(memory.write16(100, 0xABCD));

    uint32_t instruction =
        (40u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0xABCD);

    return true;
}

bool testSTHIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;
    cpu.gpr[3] = 0xABCD;

    uint32_t instruction =
        (44u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    uint16_t value = 0;

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(memory.read16(100, value));
    CHECK(value == 0xABCD);

    return true;
}

bool testLBZUIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;

    CHECK(memory.write8(104, 0xCD));

    uint32_t instruction =
        (35u << 26) | (3u << 21) |
        (4u << 16) | 4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0xCD);
    CHECK(cpu.gpr[4] == 104);

    return true;
}

bool testLHZUIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;

    CHECK(memory.write16(104, 0xABCD));

    uint32_t instruction =
        (41u << 26) | (3u << 21) |
        (4u << 16) | 4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[3] == 0xABCD);
    CHECK(cpu.gpr[4] == 104);

    return true;
}

// STBU CORRIGIDO: verifica o endereco 104.
bool testSTBUIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(1024);

    cpu.reset();
    cpu.gpr[4] = 100;
    cpu.gpr[3] = 0xEF;

    uint32_t instruction =
        (39u << 26) | (3u << 21) |
        (4u << 16) | 4u;

    auto result = interpreter.execute(cpu, memory, instruction);

    uint8_t value = 0;

    CHECK(result == Xenon::CpuStepResult::Executed);
    CHECK(cpu.gpr[4] == 104);
    CHECK(memory.read8(104, value));
    CHECK(value == 0xEF);

    return true;
}

// TESTES DE ERRO DE MEMORIA

bool testLWZMemoryErrorIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(0x100);

    cpu.reset();
    cpu.pc = 0x2000;
    cpu.gpr[4] = 0x100;
    cpu.gpr[3] = 0xDEADBEEF;

    uint32_t instruction =
        (32u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.gpr[3] == 0xDEADBEEF);
    CHECK(cpu.pc == 0x2000);

    return true;
}

bool testLBZMemoryErrorIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(0x100);

    cpu.reset();
    cpu.pc = 0x2000;
    cpu.gpr[4] = 0x100;
    cpu.gpr[3] = 0xCAFEBABE;

    uint32_t instruction =
        (34u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.gpr[3] == 0xCAFEBABE);
    CHECK(cpu.pc == 0x2000);

    return true;
}

bool testSTWMemoryErrorIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(0x100);

    cpu.reset();
    cpu.pc = 0x2000;
    cpu.gpr[4] = 0x100;
    cpu.gpr[3] = 0x12345678;

    uint32_t instruction =
        (36u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.gpr[3] == 0x12345678);
    CHECK(cpu.pc == 0x2000);

    return true;
}

bool testSTBMemoryErrorIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(0x100);

    cpu.reset();
    cpu.pc = 0x2000;
    cpu.gpr[4] = 0x100;
    cpu.gpr[3] = 0xAB;

    uint32_t instruction =
        (38u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.gpr[3] == 0xAB);
    CHECK(cpu.pc == 0x2000);

    return true;
}

bool testMemoryErrorPreservesCpuStateIntegration() {
    Xenon::CpuState cpu;
    Xenon::PowerPCInterpreter interpreter;
    Xenon::Memory memory(0x100);

    cpu.reset();

    cpu.pc = 0x3000;
    cpu.gpr[4] = 0x100;
    cpu.gpr[3] = 0x11223344;
    cpu.gpr[5] = 0x55667788;

    uint32_t instruction =
        (32u << 26) | (3u << 21) | (4u << 16);

    auto result = interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.pc == 0x3000);
    CHECK(cpu.gpr[3] == 0x11223344);
    CHECK(cpu.gpr[5] == 0x55667788);

    return true;
}

bool runTest(const char* name, bool (*test)()) {
    std::cout << "Running: " << name << std::endl;

    if (!test()) {
        std::cerr << "FAILED: " << name << std::endl;
        return false;
    }

    std::cout << "PASSED: " << name << std::endl;
    return true;
}

int main() {
    int passed = 0;

    if (runTest("ADDI Integration", testADDIIntegration)) passed++;
    else return 1;

    if (runTest("ADD Integration", testADDIntegration)) passed++;
    else return 1;

    if (runTest("LWZ Integration", testLWZIntegration)) passed++;
    else return 1;

    if (runTest("STW Integration", testSTWIntegration)) passed++;
    else return 1;

    if (runTest("Unknown Instruction", testUnknownInstructionIntegration)) passed++;
    else return 1;

    if (runTest("ORI Integration", testORIIntegration)) passed++;
    else return 1;

    if (runTest("SUBF Integration", testSUBFIntegration)) passed++;
    else return 1;

    if (runTest("LBZ Integration", testLBZIntegration)) passed++;
    else return 1;

    if (runTest("STB Integration", testSTBIntegration)) passed++;
    else return 1;

    if (runTest("Branch Integration", testBranchIntegration)) passed++;
    else return 1;

    if (runTest("LHZ Integration", testLHZIntegration)) passed++;
    else return 1;

    if (runTest("STH Integration", testSTHIntegration)) passed++;
    else return 1;

    if (runTest("LBZU Integration", testLBZUIntegration)) passed++;
    else return 1;

    if (runTest("LHZU Integration", testLHZUIntegration)) passed++;
    else return 1;

    if (runTest("STBU Integration", testSTBUIntegration)) passed++;
    else return 1;

    if (runTest("LWZ Memory Error", testLWZMemoryErrorIntegration)) passed++;
    else return 1;

    if (runTest("LBZ Memory Error", testLBZMemoryErrorIntegration)) passed++;
    else return 1;

    if (runTest("STW Memory Error", testSTWMemoryErrorIntegration)) passed++;
    else return 1;

    if (runTest("STB Memory Error", testSTBMemoryErrorIntegration)) passed++;
    else return 1;

    if (runTest("Memory Error Preserves CPU State",
                testMemoryErrorPreservesCpuStateIntegration)) passed++;
    else return 1;

    std::cout << "\nAll " << passed
              << " integration tests passed!" << std::endl;

    return 0;
}
