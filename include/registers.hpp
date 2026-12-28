#ifndef CHEAT8_REGISTERS_HPP
#define CHEAT8_REGISTERS_HPP

#include <array>
#include <cstdint>

struct Registers {
    std::array<uint8_t, 16> V{};     // Registradores V0-VF (8-bit)
    uint16_t PC{0x200};              // Program Counter (16-bit, inicia em 0x200)
    uint16_t I{0};                   // Registrador de Endereço (16-bit)

    uint8_t DT{0};                   // Delay Timer (8-bit)
    uint8_t ST{0};                   // Sound Timer (8-bit)

    uint8_t SP{0};                   // Stack Pointer (8-bit)
    std::array<uint16_t, 16> stack{}; // Pilha de 16 níveis para sub-rotinas (16-bit)
};
#endif
