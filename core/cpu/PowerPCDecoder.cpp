#include "PowerPCDecoder.h"

namespace Xenon {

DecodedInstruction PowerPCDecoder::decode(
    uint32_t instruction
) {
    DecodedInstruction decoded{};

    decoded.opcode = instruction >> 26;

    decoded.rt = (instruction >> 21) & 0x1F;
    decoded.ra = (instruction >> 16) & 0x1F;
    decoded.rb = (instruction >> 11) & 0x1F;

    decoded.immediate =
        static_cast<int16_t>(instruction & 0xFFFF);

    decoded.absolute = (instruction & 0x02) != 0;
    decoded.link = (instruction & 0x01) != 0;
    decoded.record = (instruction & 0x01) != 0;

    switch (decoded.opcode) {

        case 7:
            decoded.type = PowerPCInstructionType::MULLI;
            break;

        // SUBFIC: opcode 8
        case 8:
            decoded.type = PowerPCInstructionType::SUBFIC;
            decoded.record = false;
            break;

        case 10:
            decoded.type = PowerPCInstructionType::CMPLI;
            decoded.bf = (instruction >> 23) & 0x07;
            decoded.compare64 =
                (instruction & 0x00200000u) != 0;
            decoded.immediate =
                static_cast<int32_t>(instruction & 0xFFFFu);
            break;

        case 11:
            decoded.type = PowerPCInstructionType::CMPI;
            decoded.bf = (instruction >> 23) & 0x07;
            decoded.compare64 =
                (instruction & 0x00200000u) != 0;
            break;

        case 14:
            decoded.type = PowerPCInstructionType::ADDI;
            break;

        case 15:
            decoded.type = PowerPCInstructionType::ADDIS;
            break;

        case 24:
            decoded.type = PowerPCInstructionType::ORI;
            decoded.immediate =
                static_cast<int32_t>(instruction & 0xFFFFu);
            decoded.record = false;
            break;

        case 25:
            decoded.type = PowerPCInstructionType::ORIS;
            decoded.immediate =
                static_cast<int32_t>(instruction & 0xFFFFu);
            decoded.record = false;
            break;

        case 26:
            decoded.type = PowerPCInstructionType::XORI;
            decoded.immediate =
                static_cast<int32_t>(instruction & 0xFFFFu);
            decoded.record = false;
            break;

        case 27:
            decoded.type = PowerPCInstructionType::XORIS;
            decoded.immediate =
                static_cast<int32_t>(instruction & 0xFFFFu);
            decoded.record = false;
            break;

        case 28:
            decoded.type = PowerPCInstructionType::ANDI;
            decoded.immediate =
                static_cast<int32_t>(instruction & 0xFFFFu);
            decoded.record = true;
            break;

        case 29:
            decoded.type = PowerPCInstructionType::ANDIS;
            decoded.immediate =
                static_cast<int32_t>(instruction & 0xFFFFu);
            decoded.record = true;
            break;

        case 18: {
            decoded.type = PowerPCInstructionType::B;

            uint32_t displacement =
                instruction & 0x03FFFFFC;

            if (displacement & 0x02000000) {
                displacement |= 0xFC000000;
            }

            decoded.branchDisplacement =
                static_cast<int32_t>(displacement);

            break;
        }

        case 16: {
            decoded.type = PowerPCInstructionType::BC;

            decoded.bo = (instruction >> 21) & 0x1F;
            decoded.bi = (instruction >> 16) & 0x1F;

            uint32_t displacement =
                instruction & 0x0000FFFC;

            if (displacement & 0x00008000) {
                displacement |= 0xFFFF0000;
            }

            decoded.branchDisplacement =
                static_cast<int32_t>(displacement);

            break;
        }

        case 19: {
            decoded.xo = (instruction >> 1) & 0x3FF;

            decoded.bo = (instruction >> 21) & 0x1F;
            decoded.bi = (instruction >> 16) & 0x1F;

            if (decoded.xo == 16) {
                decoded.type = PowerPCInstructionType::BCLR;
            }
            else if (decoded.xo == 528) {
                decoded.type = PowerPCInstructionType::BCCTR;
            }

            break;
        }

        case 31: {
            decoded.xo = (instruction >> 1) & 0x3FF;

            switch (decoded.xo) {

                case 0:
                    decoded.type = PowerPCInstructionType::CMP;
                    decoded.bf = (instruction >> 23) & 0x07;
                    decoded.compare64 =
                        (instruction & 0x00200000u) != 0;
                    break;

                case 32:
                    decoded.type = PowerPCInstructionType::CMPL;
                    decoded.bf = (instruction >> 23) & 0x07;
                    decoded.compare64 =
                        (instruction & 0x00200000u) != 0;
                    break;

                case 24:
                    decoded.type = PowerPCInstructionType::SLW;
                    break;

                case 26:
                    decoded.type = PowerPCInstructionType::CNTLZW;
                    break;
               
                case 58:
                    decoded.type = PowerPCInstructionType::CNTLZD;
                    break;

                case 986:
                    decoded.type = PowerPCInstructionType::EXTSW;
                    break;

               case 922:
                   decoded.type = PowerPCInstructionType::EXTSH;
                   break; 

                case 954:
                    decoded.type = PowerPCInstructionType::EXTSB;
                    break;

                case 28:
                    decoded.type = PowerPCInstructionType::AND;
                    break;

                case 60:
                    decoded.type = PowerPCInstructionType::ANDC;
                    break;

                case 476:
                    decoded.type = PowerPCInstructionType::NAND;
                    break;

                case 124:
                    decoded.type = PowerPCInstructionType::NOR;
                    break;

                case 412:
                    decoded.type = PowerPCInstructionType::ORC;
                    break;

                case 284:
                    decoded.type = PowerPCInstructionType::EQV;
                    break;

                case 316:
                    decoded.type = PowerPCInstructionType::XOR;
                    break;

                case 444:
                    decoded.type = PowerPCInstructionType::OR;
                    break;

                case 266:
                    decoded.type = PowerPCInstructionType::ADD;
                    break;

                // ADDC: XO 10
                case 10:
                    decoded.type = PowerPCInstructionType::ADDC;
                    break;

                // ADDE: XO 138
                case 138:
                    decoded.type = PowerPCInstructionType::ADDE;
                    break;

                // ADDZE: XO 202
                case 202:
                    decoded.type = PowerPCInstructionType::ADDZE;
                    break;

                // ADDME: XO 234
                case 234:
                    decoded.type = PowerPCInstructionType::ADDME;
                    break;

                // SUBFC: XO 8
                case 8:
                    decoded.type = PowerPCInstructionType::SUBFC;
                    break;

                // SUBFE: XO 136
                case 136:
                    decoded.type = PowerPCInstructionType::SUBFE;
                    break;

                // SUBFZE: XO 200
                case 200:
                    decoded.type = PowerPCInstructionType::SUBFZE;
                    break;

                // SUBFME: XO 232
                case 232:
                    decoded.type = PowerPCInstructionType::SUBFME;
                    break;

                case 40:
                    decoded.type = PowerPCInstructionType::SUBF;
                    break;

                case 235:
                    decoded.type = PowerPCInstructionType::MULLW;
                    break;

                case 75:
                    decoded.type = PowerPCInstructionType::MULHW;
                    break;

                case 11:
                    decoded.type = PowerPCInstructionType::MULHWU;
                    break;

                case 233:
                    decoded.type = PowerPCInstructionType::MULLD;
                    break;

                case 536:
                    decoded.type = PowerPCInstructionType::SRW;
                    break;

                case 792:
                    decoded.type = PowerPCInstructionType::SRAW;
                    break;

                case 824:
                    decoded.type = PowerPCInstructionType::SRAWI;
                    break;

                case 491:
                    decoded.type = PowerPCInstructionType::DIVW;
                    break;

                case 459:
                    decoded.type = PowerPCInstructionType::DIVWU;
                    break;

                case 489:
                    decoded.type = PowerPCInstructionType::DIVD;
                    break;

                case 457:
                    decoded.type = PowerPCInstructionType::DIVDU;
                    break;

                case 104:
                    decoded.type = PowerPCInstructionType::NEG;
                    break;

                default:
                    break;
            }

            break;
        }

        case 32:
            decoded.type = PowerPCInstructionType::LWZ;
            break;

       case 33:
           decoded.type = PowerPCInstructionType::LWZU;
           break; 

        case 34:
            decoded.type = PowerPCInstructionType::LBZ;
            break;

        case 35:
            decoded.type = PowerPCInstructionType::LBZU;
            break;

        case 40:
            decoded.type = PowerPCInstructionType::LHZ;
            break;

        case 41:
            decoded.type = PowerPCInstructionType::LHZU;
            break;

        case 36:
            decoded.type = PowerPCInstructionType::STW;
            break;

        case 38:
            decoded.type = PowerPCInstructionType::STB;
            break;

        case 39:
            decoded.type = PowerPCInstructionType::STBU;
            break;

        case 44:
            decoded.type = PowerPCInstructionType::STH;
            break;

        case 45:
            decoded.type = PowerPCInstructionType::STHU;
            break;

        default:
            break;
    }

    decoded.supported =
        decoded.type != PowerPCInstructionType::Unknown;

    return decoded;
}

}
