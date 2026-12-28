#ifndef CHEAT8_KEYPAD_HPP
#define CHEAT8_KEYPAD_HPP

#include <array>
#include <chrono>
#include <cstdint>
#include <string>

class Keypad {
public:
    bool              quit{false};
    int8_t            lastKey{-1};
    static constexpr auto KEY_DEBOUNCE = std::chrono::milliseconds(50);

    // Mapeamento padrão CHIP-8 → Teclado (layout mais comum)
    // CHIP-8:  1 2 3 C    Padrão:  1 2 3 4
    //          4 5 6 D              Q W E R
    //          7 8 9 E              A S D F
    //          A 0 B F              Z X C V
    // Valores são códigos Raylib (definidos no .cpp)
    static const std::array<int, 16> DEFAULT_MAP;

    Keypad();

    void poll();
    bool isPressed(uint8_t key) const;
    void loadConfig(const std::string& filepath);
    void saveConfig(const std::string& filepath) const;
    void setMapping(uint8_t chip8Key, int rayKey);
    void resetToDefaults();

    // Acesso ao mapeamento atual (para UI de configuração)
    const std::array<int, 16>& getMapping() const { return keyMap; }

private:
    std::array<int, 16> keyMap;
    std::array<bool, 16> down{};
    std::array<std::chrono::steady_clock::time_point, 16> lastChange{};
};

#endif