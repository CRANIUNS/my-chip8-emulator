#include <chrono>
#include <format>
#include <iostream>
#include <thread>

#include "cpu.hpp"
#include "display.hpp"
#include "keypad.hpp"
#include "memory.hpp"
#include "cheat.hpp"
#include "raylib.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << std::format("Uso correto: {} <arquivo_rom> [cheat_file] [keypad_config]\n", argv[0]);
        return 1;
    }

    Memory ram;
    if (!ram.lROM(argv[1])) {
        std::cout << std::format("Erro ao carregar a ROM '{}'. Ela existe e tem < 3584 bytes?\n", argv[1]);
        return 1;
    }
    ram.loadFont();

    Display display;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(Display::WIDTH * Display::SCALE, Display::HEIGHT * Display::SCALE, "Chip-8 Emulator");
    SetTargetFPS(60);
    
    Keypad keypad;
    
    // Carregar configuração de teclado se fornecida (argv[3])
    if (argc > 3) {
        keypad.loadConfig(argv[3]);
    }
    
    CPU cpu(ram, display, keypad);
    
    Cheat cheat(ram, cpu.getRegisters(), display);
    
    // Carregar cheats se fornecido (argv[2])
    if (argc > 2) {
        cheat.loadFromFile(argv[2]);
    }

    using namespace std::chrono;
    constexpr int  CYCLES_PER_FRAME = 10;
    constexpr auto FRAME_DURATION   = milliseconds(1000 / 60);

    auto nextFrame = steady_clock::now();
    while (!WindowShouldClose() && !keypad.quit) {
        if (IsKeyPressed(KEY_F1)) cheat.toggle();
        
        if (cheat.isActive()) {
            if (IsKeyPressed(KEY_LEFT)) cheat.prevAddress();
            if (IsKeyPressed(KEY_RIGHT)) cheat.nextAddress();
            if (IsKeyPressed(KEY_KP_ADD) || IsKeyPressed(KEY_EQUAL)) cheat.increment();
            if (IsKeyPressed(KEY_KP_SUBTRACT) || IsKeyPressed(KEY_MINUS)) cheat.decrement();
            
            cheat.render();
        } else {
            keypad.poll();
            for (int i = 0; i < CYCLES_PER_FRAME && !keypad.quit; ++i) {
                cpu.execute(cpu.fetch());
            }
            cpu.tickTimers();
            display.render();
        }
        
        nextFrame += FRAME_DURATION;
        std::this_thread::sleep_until(nextFrame);
    }

    CloseWindow();
    return 0;
}