#pragma once

#include <cstdint>
#include <array>

namespace Xenon {

class CpuState {
public:
    std::array<uint64_t, 32> gpr{};

    uint64_t pc = 0;
    uint64_t lr = 0;
    uint64_t ctr = 0;

    uint32_t cr = 0;
    uint32_t xer = 0;

    void reset() {
        gpr.fill(0);
        pc = 0;
        lr = 0;
        ctr = 0;
        cr = 0;
        xer = 0;
    }
};

}
