#include "display.hpp"
#include "raylib.h"

#include <algorithm>

void Display::clear() {
    std::fill_n(pixels, WIDTH * HEIGHT, 0);
    dirty = true;
}

bool Display::drawSprite(uint8_t x, uint8_t y, std::span<const uint8_t> sprite) {
    bool collision = false;
    for (size_t row = 0; row < sprite.size(); ++row) {
        const int py = y + row;
        if (py >= HEIGHT) break;
        uint8_t bits = sprite[row];
        for (int col = 0; col < 8; ++col) {
            if ((bits & (0x80 >> col)) == 0) continue;
            const int px = x + col;
            if (px >= WIDTH) break;
            const size_t idx = py * WIDTH + px;
            if (pixels[idx] == 1) collision = true;
            pixels[idx] ^= 1;
            dirty = true;
        }
    }
    return collision;
}

void Display::render() {
    if (!dirty) return;
    BeginDrawing();
    ClearBackground(BLACK);
    for (int y = 0; y < HEIGHT; ++y)
        for (int x = 0; x < WIDTH; ++x)
            if (pixels[y * WIDTH + x])
                DrawRectangle(x * SCALE, y * SCALE, SCALE, SCALE, GREEN);
    EndDrawing();
    dirty = false;
}