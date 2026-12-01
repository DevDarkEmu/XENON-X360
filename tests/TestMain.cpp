
// NOVOS TESTES: LBZ, LHZ, STB E STH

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

    auto result =
        interpreter.execute(cpu, memory, instruction);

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

    auto result =
        interpreter.execute(cpu, memory, instruction);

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

    auto result =
        interpreter.execute(cpu, memory, instruction);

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

    auto result =
        interpreter.execute(cpu, memory, instruction);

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

    auto result =
        interpreter.execute(cpu, memory, instruction);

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

    auto result =
        interpreter.execute(cpu, memory, instruction);

    CHECK(result == Xenon::CpuStepResult::MemoryAccessError);
    CHECK(cpu.pc == 0x18000);

    return true;
}
