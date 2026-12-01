#include "Memory.h"

namespace Xenon {

Memory::Memory(std::size_t size)
    : data(size, 0) {
}

bool Memory::isValid(
    uint64_t address,
    std::size_t length
) const {
    if (address > data.size()) {
        return false;
    }

    return length <= data.size() -
        static_cast<std::size_t>(address);
}

bool Memory::read8(
    uint64_t address,
    uint8_t& value
) const {
    if (!isValid(address, 1)) return false;

    value = data[address];
    return true;
}

bool Memory::read16(
    uint64_t address,
    uint16_t& value
) const {
    if (!isValid(address, 2)) return false;

    value = (uint16_t(data[address]) << 8) |
             uint16_t(data[address + 1]);

    return true;
}

bool Memory::read32(
    uint64_t address,
    uint32_t& value
) const {
    if (!isValid(address, 4)) return false;

    value = (uint32_t(data[address]) << 24) |
            (uint32_t(data[address + 1]) << 16) |
            (uint32_t(data[address + 2]) << 8) |
             uint32_t(data[address + 3]);

    return true;
}

bool Memory::write8(
    uint64_t address,
    uint8_t value
) {
    if (!isValid(address, 1)) return false;

    data[address] = value;
    return true;
}

bool Memory::write16(
    uint64_t address,
    uint16_t value
) {
    if (!isValid(address, 2)) return false;

    data[address] = value >> 8;
    data[address + 1] = value & 0xFF;

    return true;
}

bool Memory::write32(
    uint64_t address,
    uint32_t value
) {
    if (!isValid(address, 4)) return false;

    data[address] = value >> 24;
    data[address + 1] = value >> 16;
    data[address + 2] = value >> 8;
    data[address + 3] = value;

    return true;
}

std::size_t Memory::size() const {
    return data.size();
}

}
