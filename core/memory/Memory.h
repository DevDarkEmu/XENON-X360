#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

namespace Xenon {

class Memory {
public:
    explicit Memory(std::size_t size);

    bool read8(uint64_t address, uint8_t& value) const;
    bool read16(uint64_t address, uint16_t& value) const;
    bool read32(uint64_t address, uint32_t& value) const;

    bool write8(uint64_t address, uint8_t value);
    bool write16(uint64_t address, uint16_t value);
    bool write32(uint64_t address, uint32_t value);

    std::size_t size() const;

private:
    std::vector<uint8_t> data;

    bool isValid(uint64_t address,
                 std::size_t length) const;
};

}
