cmake_minimum_required(VERSION 3.22)

project(XENON_X360 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(xenon_core STATIC
    core/cpu/PowerPCInterpreter.cpp
    core/cpu/PowerPCDecoder.cpp
    core/memory/Memory.cpp
)

target_include_directories(xenon_core PUBLIC
    core/cpu
    core/memory
)

target_compile_options(xenon_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

enable_testing()

# Core Tests
add_executable(xenon_tests tests/TestMain.cpp)
target_link_libraries(xenon_tests PRIVATE xenon_core)
add_test(NAME XENON_Core_Tests COMMAND xenon_tests)

# Decoder Tests
add_executable(xenon_decoder_tests tests/PowerPCDecoderTests.cpp)
target_link_libraries(xenon_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_Decoder_Tests COMMAND xenon_decoder_tests)

# Integration Tests
add_executable(xenon_integration_tests tests/PowerPCIntegrationTests.cpp)
target_link_libraries(xenon_integration_tests PRIVATE xenon_core)
add_test(NAME XENON_Integration_Tests COMMAND xenon_integration_tests)

# Compare Tests
add_executable(xenon_compare_tests tests/PowerPCCompareTests.cpp)
target_link_libraries(xenon_compare_tests PRIVATE xenon_core)
add_test(NAME XENON_Compare_Tests COMMAND xenon_compare_tests)

# Compare Immediate Tests
add_executable(xenon_compare_immediate_tests tests/PowerPCCompareImmediateTests.cpp)
target_link_libraries(xenon_compare_immediate_tests PRIVATE xenon_core)
add_test(NAME XENON_Compare_Immediate_Tests COMMAND xenon_compare_immediate_tests)

# Compare64 Tests
add_executable(xenon_compare64_tests tests/PowerPCCompare64Tests.cpp)
target_link_libraries(xenon_compare64_tests PRIVATE xenon_core)
add_test(NAME XENON_Compare64_Tests COMMAND xenon_compare64_tests)

# MULLD Decoder
add_executable(xenon_mulld_decoder_tests tests/PowerPCMULLDDecoderTests.cpp)
target_link_libraries(xenon_mulld_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_MULLD_Decoder_Tests COMMAND xenon_mulld_decoder_tests)

# MULLD Runtime
add_executable(xenon_mulld_tests tests/PowerPCMULLDTests.cpp)
target_link_libraries(xenon_mulld_tests PRIVATE xenon_core)
add_test(NAME XENON_MULLD_Tests COMMAND xenon_mulld_tests)

# MULHW Decoder
add_executable(xenon_mulhw_decoder_tests tests/PowerPCMULHWDecoderTests.cpp)
target_link_libraries(xenon_mulhw_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_MULHW_Decoder_Tests COMMAND xenon_mulhw_decoder_tests)

# MULHW Runtime
add_executable(xenon_mulhw_tests tests/PowerPCMULHWTests.cpp)
target_link_libraries(xenon_mulhw_tests PRIVATE xenon_core)
add_test(NAME XENON_MULHW_Tests COMMAND xenon_mulhw_tests)

# MULHWU Decoder
add_executable(xenon_mulhwu_decoder_tests tests/PowerPCMULHWUDecoderTests.cpp)
target_link_libraries(xenon_mulhwu_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_MULHWU_Decoder_Tests COMMAND xenon_mulhwu_decoder_tests)

# MULHWU Runtime
add_executable(xenon_mulhwu_tests tests/PowerPCMULHWUTests.cpp)
target_link_libraries(xenon_mulhwu_tests PRIVATE xenon_core)
add_test(NAME XENON_MULHWU_Tests COMMAND xenon_mulhwu_tests)

# MULLI Decoder
add_executable(xenon_mulli_decoder_tests tests/PowerPCMULLIDecoderTests.cpp)
target_link_libraries(xenon_mulli_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_MULLI_Decoder_Tests COMMAND xenon_mulli_decoder_tests)

# MULLI Runtime
add_executable(xenon_mulli_tests tests/PowerPCMULLITests.cpp)
target_link_libraries(xenon_mulli_tests PRIVATE xenon_core)
add_test(NAME XENON_MULLI_Tests COMMAND xenon_mulli_tests)

# MULLW Decoder
add_executable(xenon_mullw_tests tests/PowerPCMULLWDecoderTests.cpp)
target_link_libraries(xenon_mullw_tests PRIVATE xenon_core)
add_test(NAME XENON_MULLW_Tests COMMAND xenon_mullw_tests)

# MULLW Runtime
add_executable(xenon_mullw_runtime_tests tests/PowerPCMULLWTests.cpp)
target_link_libraries(xenon_mullw_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_MULLW_Runtime_Tests COMMAND xenon_mullw_runtime_tests)

# DIVW Decoder
add_executable(xenon_divw_decoder_tests tests/PowerPCDIVWDecoderTests.cpp)
target_link_libraries(xenon_divw_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_DIVW_Decoder_Tests COMMAND xenon_divw_decoder_tests)

# DIVW Runtime
add_executable(xenon_divw_tests tests/PowerPCDIVWTests.cpp)
target_link_libraries(xenon_divw_tests PRIVATE xenon_core)
add_test(NAME XENON_DIVW_Tests COMMAND xenon_divw_tests)

# DIVWU Decoder
add_executable(xenon_divwu_decoder_tests tests/PowerPCDIVWUDecoderTests.cpp)
target_link_libraries(xenon_divwu_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_DIVWU_Decoder_Tests COMMAND xenon_divwu_decoder_tests)

# DIVWU Runtime
add_executable(xenon_divwu_tests tests/PowerPCDIVWUTests.cpp)
target_link_libraries(xenon_divwu_tests PRIVATE xenon_core)
add_test(NAME XENON_DIVWU_Tests COMMAND xenon_divwu_tests)

# DIVD Decoder
add_executable(xenon_divd_decoder_tests tests/PowerPCDIVDDecoderTests.cpp)
target_link_libraries(xenon_divd_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_DIVD_Decoder_Tests COMMAND xenon_divd_decoder_tests)

# DIVD Runtime
add_executable(xenon_divd_runtime_tests tests/PowerPCDIVDTests.cpp)
target_link_libraries(xenon_divd_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_DIVD_Runtime_Tests COMMAND xenon_divd_runtime_tests)

# DIVDU Decoder
add_executable(xenon_divdu_decoder_tests tests/PowerPCDIVDUDecoderTests.cpp)
target_link_libraries(xenon_divdu_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_DIVDU_Decoder_Tests COMMAND xenon_divdu_decoder_tests)

# NEG Decoder
add_executable(xenon_neg_decoder_tests tests/PowerPCNEGDecoderTests.cpp)
target_link_libraries(xenon_neg_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_NEG_Decoder_Tests COMMAND xenon_neg_decoder_tests)

# NEG Runtime
add_executable(xenon_neg_runtime_tests tests/PowerPCNEGTests.cpp)
target_link_libraries(xenon_neg_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_NEG_Runtime_Tests COMMAND xenon_neg_runtime_tests)

# CNTLZW Decoder
add_executable(xenon_cntlzw_decoder_tests tests/PowerPCCNTLZWDecoderTests.cpp)
target_link_libraries(xenon_cntlzw_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_CNTLZW_Decoder_Tests COMMAND xenon_cntlzw_decoder_tests)

# DIVDU Runtime
add_executable(xenon_divdu_runtime_tests tests/PowerPCDIVDUTests.cpp)
target_link_libraries(xenon_divdu_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_DIVDU_Runtime_Tests COMMAND xenon_divdu_runtime_tests)

# SRW Decoder
add_executable(xenon_srw_decoder_tests tests/PowerPCSRWDecoderTests.cpp)
target_link_libraries(xenon_srw_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SRW_Decoder_Tests COMMAND xenon_srw_decoder_tests)

# SRW Runtime
add_executable(xenon_srw_tests tests/PowerPCSRWTests.cpp)
target_link_libraries(xenon_srw_tests PRIVATE xenon_core)
add_test(NAME XENON_SRW_Tests COMMAND xenon_srw_tests)

# SRAW Decoder
add_executable(xenon_sraw_decoder_tests tests/PowerPCSRAWDecoderTests.cpp)
target_link_libraries(xenon_sraw_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SRAW_Decoder_Tests COMMAND xenon_sraw_decoder_tests)

# SRAWI Decoder
add_executable(xenon_srawi_decoder_tests tests/PowerPCSRAWIDecoderTests.cpp)
target_link_libraries(xenon_srawi_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SRAWI_Decoder_Tests COMMAND xenon_srawi_decoder_tests)

# SRAWI Runtime
add_executable(xenon_srawi_tests tests/PowerPCSRAWITests.cpp)
target_link_libraries(xenon_srawi_tests PRIVATE xenon_core)
add_test(NAME XENON_SRAWI_Tests COMMAND xenon_srawi_tests)

# SLW Decoder
add_executable(xenon_slw_decoder_tests tests/PowerPCSLWDecoderTests.cpp)
target_link_libraries(xenon_slw_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SLW_Decoder_Tests COMMAND xenon_slw_decoder_tests)

# SLW Runtime
add_executable(xenon_slw_tests tests/PowerPCSLWTests.cpp)
target_link_libraries(xenon_slw_tests PRIVATE xenon_core)
add_test(NAME XENON_SLW_Tests COMMAND xenon_slw_tests)

# AND Decoder
add_executable(xenon_and_decoder_tests tests/PowerPCANDDecoderTests.cpp)
target_link_libraries(xenon_and_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_AND_Decoder_Tests COMMAND xenon_and_decoder_tests)

# AND Runtime
add_executable(xenon_and_tests tests/PowerPCANDTests.cpp)
target_link_libraries(xenon_and_tests PRIVATE xenon_core)
add_test(NAME XENON_AND_Tests COMMAND xenon_and_tests)

# OR Runtime
add_executable(xenon_or_tests tests/PowerPCORTests.cpp)
target_link_libraries(xenon_or_tests PRIVATE xenon_core)
add_test(NAME XENON_OR_Tests COMMAND xenon_or_tests)

# OR Decoder
add_executable(xenon_or_decoder_tests tests/PowerPCORDecoderTests.cpp)
target_link_libraries(xenon_or_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_OR_Decoder_Tests COMMAND xenon_or_decoder_tests)

# XOR Decoder
add_executable(xenon_xor_decoder_tests tests/PowerPCXORDecoderTests.cpp)
target_link_libraries(xenon_xor_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_XOR_Decoder_Tests COMMAND xenon_xor_decoder_tests)

# XOR Runtime
add_executable(xenon_xor_tests tests/PowerPCXORTests.cpp)
target_link_libraries(xenon_xor_tests PRIVATE xenon_core)
add_test(NAME XENON_XOR_Tests COMMAND xenon_xor_tests)

# NAND Decoder
add_executable(xenon_nand_decoder_tests tests/PowerPCNANDDecoderTests.cpp)
target_link_libraries(xenon_nand_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_NAND_Decoder_Tests COMMAND xenon_nand_decoder_tests)

# NAND Runtime
add_executable(xenon_nand_tests tests/PowerPCNANDTests.cpp)
target_link_libraries(xenon_nand_tests PRIVATE xenon_core)
add_test(NAME XENON_NAND_Tests COMMAND xenon_nand_tests)

# NOR Decoder
add_executable(xenon_nor_decoder_tests tests/PowerPCNORDecoderTests.cpp)
target_link_libraries(xenon_nor_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_NOR_Decoder_Tests COMMAND xenon_nor_decoder_tests)

# NOR Runtime
add_executable(xenon_nor_tests tests/PowerPCNORTests.cpp)
target_link_libraries(xenon_nor_tests PRIVATE xenon_core)
add_test(NAME XENON_NOR_Tests COMMAND xenon_nor_tests)

# ORC Decoder
add_executable(xenon_orc_decoder_tests tests/PowerPCORCDecoderTests.cpp)
target_link_libraries(xenon_orc_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_ORC_Decoder_Tests COMMAND xenon_orc_decoder_tests)

# ORC Runtime
add_executable(xenon_orc_tests tests/PowerPCORCTests.cpp)
target_link_libraries(xenon_orc_tests PRIVATE xenon_core)
add_test(NAME XENON_ORC_Tests COMMAND xenon_orc_tests)

# EQV Decoder
add_executable(xenon_eqv_decoder_tests tests/PowerPCEQVDecoderTests.cpp)
target_link_libraries(xenon_eqv_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_EQV_Decoder_Tests COMMAND xenon_eqv_decoder_tests)

# EQV Runtime
add_executable(xenon_eqv_tests tests/PowerPCEQVTests.cpp)
target_link_libraries(xenon_eqv_tests PRIVATE xenon_core)
add_test(NAME XENON_EQV_Tests COMMAND xenon_eqv_tests)

# ANDC Decoder and Runtime
add_executable(xenon_andc_tests tests/PowerPCANDCTests.cpp)
target_link_libraries(xenon_andc_tests PRIVATE xenon_core)
add_test(NAME XENON_ANDC_Tests COMMAND xenon_andc_tests)

# ANDIS Decoder and Runtime
add_executable(xenon_andis_tests tests/PowerPCANDISTests.cpp)
target_link_libraries(xenon_andis_tests PRIVATE xenon_core)
add_test(NAME XENON_ANDIS_Tests COMMAND xenon_andis_tests)

# ANDI Decoder and Runtime
add_executable(xenon_andi_tests tests/PowerPCANDITests.cpp)
target_link_libraries(xenon_andi_tests PRIVATE xenon_core)
add_test(NAME XENON_ANDI_Tests COMMAND xenon_andi_tests)

# XORIS Decoder and Runtime
add_executable(xenon_xoris_tests tests/PowerPCXORISTests.cpp)
target_link_libraries(xenon_xoris_tests PRIVATE xenon_core)
add_test(NAME XENON_XORIS_Tests COMMAND xenon_xoris_tests)

# ORI Decoder and Runtime
add_executable(xenon_ori_tests tests/PowerPCORITests.cpp)
target_link_libraries(xenon_ori_tests PRIVATE xenon_core)
add_test(NAME XENON_ORI_Tests COMMAND xenon_ori_tests)

# ADDI Decoder and Runtime
add_executable(xenon_addi_tests tests/PowerPCADDITests.cpp)
target_link_libraries(xenon_addi_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDI_Tests COMMAND xenon_addi_tests)

# ADDIS Decoder and Runtime
add_executable(xenon_addis_tests tests/PowerPCADDISTests.cpp)
target_link_libraries(xenon_addis_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDIS_Tests COMMAND xenon_addis_tests)

# SUBF Decoder
add_executable(xenon_subf_decoder_tests tests/PowerPCSUBFDecoderTests.cpp)
target_link_libraries(xenon_subf_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBF_Decoder_Tests COMMAND xenon_subf_decoder_tests)

# SUBF Runtime
add_executable(xenon_subf_tests tests/PowerPCSUBFTests.cpp)
target_link_libraries(xenon_subf_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBF_Tests COMMAND xenon_subf_tests)

# ADD Decoder
add_executable(xenon_add_decoder_tests tests/PowerPCADDDecoderTests.cpp)
target_link_libraries(xenon_add_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_ADD_Decoder_Tests COMMAND xenon_add_decoder_tests)

# ADD Runtime
add_executable(xenon_add_tests tests/PowerPCADDTests.cpp)
target_link_libraries(xenon_add_tests PRIVATE xenon_core)
add_test(NAME XENON_ADD_Tests COMMAND xenon_add_tests)

# ADDC Decoder
add_executable(xenon_addc_decoder_tests tests/PowerPCADDCDecoderTests.cpp)
target_link_libraries(xenon_addc_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDC_Decoder_Tests COMMAND xenon_addc_decoder_tests)

# ADDC Runtime
add_executable(xenon_addc_tests tests/PowerPCADDCtests.cpp)
target_link_libraries(xenon_addc_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDC_Tests COMMAND xenon_addc_tests)

# ADDE Decoder
add_executable(xenon_adde_decoder_tests tests/PowerPCADDEDecoderTests.cpp)
target_link_libraries(xenon_adde_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDE_Decoder_Tests COMMAND xenon_adde_decoder_tests)

# ADDE Runtime
add_executable(xenon_adde_tests tests/PowerPCADDETests.cpp)
target_link_libraries(xenon_adde_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDE_Tests COMMAND xenon_adde_tests)

# ADDZE Decoder
add_executable(xenon_addze_decoder_tests tests/PowerPCADDZEDecoderTests.cpp)
target_link_libraries(xenon_addze_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDZE_Decoder_Tests COMMAND xenon_addze_decoder_tests)

# ADDZE Runtime
add_executable(xenon_addze_tests tests/PowerPCADDZETests.cpp)
target_link_libraries(xenon_addze_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDZE_Tests COMMAND xenon_addze_tests)

# ADDME Decoder
add_executable(xenon_addme_decoder_tests tests/PowerPCADMEDecoderTests.cpp)
target_link_libraries(xenon_addme_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDME_Decoder_Tests COMMAND xenon_addme_decoder_tests)

# ADDME Runtime
add_executable(xenon_addme_tests tests/PowerPCADMETests.cpp)
target_link_libraries(xenon_addme_tests PRIVATE xenon_core)
add_test(NAME XENON_ADDME_Tests COMMAND xenon_addme_tests)

# SUBFC Decoder
add_executable(xenon_subfc_decoder_tests tests/PowerPCSUBFCDecoderTests.cpp)
target_link_libraries(xenon_subfc_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFC_Decoder_Tests COMMAND xenon_subfc_decoder_tests)

# SUBFC Runtime
add_executable(xenon_subfc_tests tests/PowerPCSUBFCTests.cpp)
target_link_libraries(xenon_subfc_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFC_Tests COMMAND xenon_subfc_tests)

# SUBFE Decoder
add_executable(xenon_subfe_decoder_tests tests/PowerPCSUBFEDecoderTests.cpp)
target_link_libraries(xenon_subfe_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFE_Decoder_Tests COMMAND xenon_subfe_decoder_tests)

# SUBFE Runtime
add_executable(xenon_subfe_tests tests/PowerPCSUBFETests.cpp)
target_link_libraries(xenon_subfe_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFE_Tests COMMAND xenon_subfe_tests)

# SUBFZE Decoder
add_executable(xenon_subfze_decoder_tests tests/PowerPCSUBFZEDecoderTests.cpp)
target_link_libraries(xenon_subfze_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFZE_Decoder_Tests COMMAND xenon_subfze_decoder_tests)

# SUBFZE Runtime
add_executable(xenon_subfze_tests tests/PowerPCSUBFZETests.cpp)
target_link_libraries(xenon_subfze_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFZE_Tests COMMAND xenon_subfze_tests)

# SUBFME Decoder
add_executable(xenon_subfme_decoder_tests tests/PowerPCSUBFMEDecoderTests.cpp)
target_link_libraries(xenon_subfme_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFME_Decoder_Tests COMMAND xenon_subfme_decoder_tests)

# SUBFME Runtime
add_executable(xenon_subfme_tests tests/PowerPCSUBFMETests.cpp)
target_link_libraries(xenon_subfme_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFME_Tests COMMAND xenon_subfme_tests)

# SUBFIC Decoder
add_executable(xenon_subfic_decoder_tests tests/PowerPCSUBFICDecoderTests.cpp)
target_link_libraries(xenon_subfic_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFIC_Decoder_Tests COMMAND xenon_subfic_decoder_tests)

# SUBFIC Runtime
add_executable(xenon_subfic_tests tests/PowerPCSUBFICTests.cpp)
target_link_libraries(xenon_subfic_tests PRIVATE xenon_core)
add_test(NAME XENON_SUBFIC_Tests COMMAND xenon_subfic_tests)

# CNTLZW Runtime
add_executable(xenon_cntlzw_runtime_tests tests/PowerPCNTLZWTests.cpp)
target_link_libraries(xenon_cntlzw_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_CNTLZW_Runtime_Tests COMMAND xenon_cntlzw_runtime_tests)

# CNTLZD Decoder
add_executable(xenon_cntlzd_decoder_tests tests/PowerPCNTLZDDecoderTests.cpp)
target_link_libraries(xenon_cntlzd_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_CNTLZD_Decoder_Tests COMMAND xenon_cntlzd_decoder_tests)

# CNTLZD Runtime
add_executable(xenon_cntlzd_runtime_tests tests/PowerPCNTLZDTests.cpp)
target_link_libraries(xenon_cntlzd_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_CNTLZD_Runtime_Tests COMMAND xenon_cntlzd_runtime_tests)

# EXTSW Decoder
add_executable(xenon_extsw_decoder_tests tests/PowerPCEXTSWDecoderTests.cpp)
target_link_libraries(xenon_extsw_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_EXTSW_Decoder_Tests COMMAND xenon_extsw_decoder_tests)

# EXTSW Runtime
add_executable(xenon_extsw_runtime_tests tests/PowerPCEXTSWTests.cpp)
target_link_libraries(xenon_extsw_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_EXTSW_Runtime_Tests COMMAND xenon_extsw_runtime_tests)

# EXTSH Decoder
add_executable(xenon_extsh_decoder_tests tests/PowerPCEXTSHDecoderTests.cpp)
target_link_libraries(xenon_extsh_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_EXTSH_Decoder_Tests COMMAND xenon_extsh_decoder_tests)

# EXTSH Runtime
add_executable(xenon_extsh_runtime_tests tests/PowerPCEXTSHTests.cpp)
target_link_libraries(xenon_extsh_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_EXTSH_Runtime_Tests COMMAND xenon_extsh_runtime_tests)

# EXTSB Decoder
add_executable(xenon_extsb_decoder_tests tests/PowerPCEXTSBDecoderTests.cpp)
target_link_libraries(xenon_extsb_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_EXTSB_Decoder_Tests COMMAND xenon_extsb_decoder_tests)

# EXTSB Runtime
add_executable(xenon_extsb_runtime_tests tests/PowerPCEXTSBTests.cpp)
target_link_libraries(xenon_extsb_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_EXTSB_Runtime_Tests COMMAND xenon_extsb_runtime_tests)

# LWZ Decoder
add_executable(xenon_lwz_decoder_tests tests/PowerPCLWZDecoderTests.cpp)
target_link_libraries(xenon_lwz_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_LWZ_Decoder_Tests COMMAND xenon_lwz_decoder_tests)

# LWZ Runtime
add_executable(xenon_lwz_runtime_tests tests/PowerPCLWZTests.cpp)
target_link_libraries(xenon_lwz_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_LWZ_Runtime_Tests COMMAND xenon_lwz_runtime_tests)

# LWZU Decoder
add_executable(xenon_lwzu_decoder_tests tests/PowerPCLWZUDecoderTests.cpp)
target_link_libraries(xenon_lwzu_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_LWZU_Decoder_Tests COMMAND xenon_lwzu_decoder_tests)

# LWZU Runtime
add_executable(xenon_lwzu_runtime_tests tests/PowerPCLWZUTests.cpp)
target_link_libraries(xenon_lwzu_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_LWZU_Runtime_Tests COMMAND xenon_lwzu_runtime_tests)

# LBZ Decoder
add_executable(xenon_lbz_decoder_tests tests/PowerPCLBZDecoderTests.cpp)
target_link_libraries(xenon_lbz_decoder_tests PRIVATE xenon_core)
add_test(NAME XENON_LBZ_Decoder_Tests COMMAND xenon_lbz_decoder_tests)


# LBZ Runtime
add_executable(xenon_lbz_runtime_tests tests/PowerPCLBZTests.cpp)
target_link_libraries(xenon_lbz_runtime_tests PRIVATE xenon_core)
add_test(NAME XENON_LBZ_Runtime_Tests COMMAND xenon_lbz_runtime_tests)
