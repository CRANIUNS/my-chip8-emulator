#include "memory.hpp"

#include <algorithm>
#include <fstream>

std::span<const uint8_t> Memory::rMEM(uint16_t beg, uint16_t end) const {
    if (beg <= end && static_cast<size_t>(end) < memory.size()) {
        return std::span<const uint8_t>(memory.data() + beg,
                                        static_cast<size_t>(end) - beg + 1);
    }
    return {};
}

uint8_t Memory::readByte(uint16_t address) const {
    if (static_cast<size_t>(address) < memory.size()) {
        return memory[address];
    }
    return 0;
}

void Memory::wMEM(uint16_t address, uint8_t value) {
    if (static_cast<size_t>(address) < memory.size()) {
        memory[address] = value;
    }
}

void Memory::cMEM(uint16_t beg, uint16_t end) {
    if (static_cast<size_t>(end) >= memory.size()) {
        end = static_cast<uint16_t>(memory.size() - 1);
    }
    if (beg <= end) {
        std::fill(memory.begin() + beg, memory.begin() + static_cast<size_t>(end) + 1, 0);
    }
}

void Memory::cMEM() {
    cMEM(0, static_cast<uint16_t>(memory.size() - 1));
}

bool Memory::lROM(const std::string& filepath) {
    std::ifstream file(filepath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) return false;

    const std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    if (size > (4096 - 0x200)) return false;

    return static_cast<bool>(file.read(reinterpret_cast<char*>(memory.data() + 0x200), size));
}

void Memory::loadFont() {
    static constexpr std::array<uint8_t, 80> font = {
        0xF0,0x90,0x90,0x90,0xF0,0x20,0x60,0x20,0x20,0x70,0xF0,0x10,0xF0,0x80,0xF0,
        0xF0,0x10,0xF0,0x10,0xF0,0x90,0x90,0xF0,0x10,0x10,0xF0,0x80,0xF0,0x10,0xF0,
        0xF0,0x80,0xF0,0x90,0xF0,0xF0,0x80,0xF0,0x90,0xF0,0xF0,0x90,0xF0,0x90,0x90,
        0xE0,0x90,0xE0,0x90,0xE0,0xF0,0x80,0x80,0x80,0xF0,0xE0,0x90,0x90,0x90,0xE0,
        0xF0,0x80,0xF0,0x80,0xF0,0xF0,0x80,0xF0,0x80,0x80,
    };
    for (size_t i = 0; i < font.size(); ++i) {
        memory[0x50 + i] = font[i];
    }
}