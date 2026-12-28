#include "keypad.hpp"
#include "raylib.h"
#include <fstream>
#include <sstream>


// Definição do mapeamento padrão (valores Raylib)
const std::array<int, 16> Keypad::DEFAULT_MAP = {
    49, 50, 51, 52,   // '1','2','3','4'  -> 0x1,0x2,0x3,0xC
    KEY_Q, KEY_W, KEY_E, KEY_R,           // 0x4,0x5,0x6,0xD
    KEY_A, KEY_S, KEY_D, KEY_F,           // 0x7,0x8,0x9,0xE
    KEY_Z, KEY_X, KEY_C, KEY_V            // 0xA,0x0,0xB,0xF
};

Keypad::Keypad() {
    resetToDefaults();
}

void Keypad::resetToDefaults() {
    keyMap = DEFAULT_MAP;
}

void Keypad::poll() {
    const auto now = std::chrono::steady_clock::now();
    for (int k = 0; k < 16; ++k) {
        const bool isNowDown = IsKeyDown(keyMap[k]);
        const bool wasDown = down[k];
        if (isNowDown && !wasDown && (now - lastChange[k]) > KEY_DEBOUNCE) {
            lastKey = static_cast<int8_t>(k);
            lastChange[k] = now;
        }
        if (isNowDown != wasDown) {
            down[k] = isNowDown;
            lastChange[k] = now;
        }
    }
    if (IsKeyPressed(KEY_ESCAPE)) quit = true;
}

bool Keypad::isPressed(uint8_t key) const {
    if (key >= static_cast<uint8_t>(down.size())) return false;
    const auto now = std::chrono::steady_clock::now();
    return down[key] && (now - lastChange[key]) < KEY_DEBOUNCE;
}

void Keypad::setMapping(uint8_t chip8Key, int rayKey) {
    if (chip8Key < 16) {
        keyMap[chip8Key] = rayKey;
    }
}

void Keypad::loadConfig(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string chip8KeyStr, rayKeyStr;
        if (iss >> chip8KeyStr >> rayKeyStr) {
            try {
                uint8_t chip8Key = static_cast<uint8_t>(std::stoul(chip8KeyStr, nullptr, 0));
                int rayKey = std::stoi(rayKeyStr);
                if (chip8Key < 16) {
                    keyMap[chip8Key] = rayKey;
                }
            } catch (...) {
                // Ignora linhas malformadas
            }
        }
    }
}

void Keypad::saveConfig(const std::string& filepath) const {
    std::ofstream file(filepath);
    if (!file.is_open()) return;

    file << "# Mapeamento CHIP-8 -> Raylib Key Codes\n";
    file << "# Formato: chip8_key raylib_key_code\n";
    file << "# CHIP-8 keys: 0x0-0xF (0-15)\n";
    file << "# Raylib keys: veja raylib.h (ex: KEY_A=65, KEY_1=49)\n\n";

    static constexpr const char* keyNames[16] = {
        "0x0", "0x1", "0x2", "0x3", "0x4", "0x5", "0x6", "0x7",
        "0x8", "0x9", "0xA", "0xB", "0xC", "0xD", "0xE", "0xF"
    };

    for (int i = 0; i < 16; ++i) {
        file << keyNames[i] << " " << keyMap[i] << "\n";
    }
}
