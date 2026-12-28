#ifndef CHEAT8_MEMORY_HPP
#define CHEAT8_MEMORY_HPP

#include <array>
#include <cstdint>
#include <span>
#include <string>

// Memória do CHIP-8: 4096 bytes (0x000-0xFFF)
using RAM = std::array<uint8_t, 4096>;

class Memory {
private:
    RAM memory{};

public:
    Memory() = default;

    // Visão (span) de um intervalo [beg, end] sem copiar dados; vazio se inválido
    std::span<const uint8_t> rMEM(uint16_t beg, uint16_t end) const;

    // Lê um único byte (retorna 0 se o endereço for inválido)
    uint8_t readByte(uint16_t address) const;

    // Escreve um byte com checagem de limite
    void wMEM(uint16_t address, uint8_t value);

    // Limpa o intervalo [beg, end] (inclusivo)
    void cMEM(uint16_t beg, uint16_t end);

    // Limpa a RAM inteira
    void cMEM();

    // Carrega a ROM binária a partir de 0x200 (onde o PC começa)
    bool lROM(const std::string& filepath);

    // Carrega os sprites da fonte (dígitos 0-F) a partir de 0x50
    void loadFont();
};

#endif // CHEAT8_MEMORY_HPP