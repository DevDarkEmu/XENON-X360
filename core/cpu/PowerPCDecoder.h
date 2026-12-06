#pragma once

#include <cstdint>

namespace Xenon {

enum class PowerPCInstructionType {
    Unknown,

    ADDI,
    ADDIS,
    SUBFIC,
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
    DIVD,
    DIVDU,

    SRW,
    SRAW,
    SRAWI,
    CNTLZW,
    CNTLZD,
    EXTSW,
    EXTSH,
    EXTSB,

    ADD,
    ADDC,
    ADDE,
    ADDZE,
    ADDME,

    SUBF,
    SUBFC,
    SUBFE,
    SUBFZE,
    SUBFME,
    NEG,

    LWZ,
    LWZU,
    LBZ,
    LBZU,
    LHZ,
    LHZU,

    STW,
    STB,
    STBU,
    STH,
    STHU,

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

    uint32_t bf = 0;
    uint32_t bo = 0;
    uint32_t bi = 0;

    int32_t branchDisplacement = 0;

    bool absolute = false;
    bool link = false;
    bool record = false;
    bool compare64 = false;
    bool supported = false;
};

class PowerPCDecoder {
public:
    static DecodedInstruction decode(uint32_t instruction);
};

}
