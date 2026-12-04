#pragma once

#include <cstdint>

namespace Xenon {

enum class PowerPCInstructionType {
    Unknown,

    ADDI,
    ADDIS,
    MULLI,
    ORI,
    ORIS,
    XORI,
    XORIS,
    ANDI,
    ANDIS,

    CMPI,
    CMPLI,
    CMPL,

    B,
    BC,
    BCLR,
    BCCTR,

    CMP,
    SLW,
    AND,
    ANDC,
    OR,
    XOR,
    NAND,
    NOR,
    ORC,
    EQV,

    MULLD,
    MULHW,
    MULHWU,
    MULLW,

    DIVW,
    DIVWU,

    SRW,
    SRAW,
    SRAWI,

    ADD,
    ADDC,
    ADDE,
    ADDZE,
    ADDME,

    SUBF,
    SUBFC,
    SUBFE,
    SUBFZE,

    UnknownInstruction
};

struct DecodedInstruction {
    PowerPCInstructionType type =
        PowerPCInstructionType::Unknown;

    uint32_t opcode = 0;
    uint32_t rt = 0;
    uint32_t ra = 0;
    uint32_t rb = 0;
    uint32_t xo = 0;

    int32_t immediate = 0;

    bool record = false;
    bool supported = false;
};

class PowerPCDecoder {
public:
    static DecodedInstruction decode(uint32_t instruction);
};

}
