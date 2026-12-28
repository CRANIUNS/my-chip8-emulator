#ifndef CHEAT8_DISPLAY_HPP
#define CHEAT8_DISPLAY_HPP

#include <cstdint>
#include <span>

class Display {
public:
    static constexpr int WIDTH  = 64;
    static constexpr int HEIGHT = 32;
    static constexpr int SCALE  = 10;

    unsigned char pixels[WIDTH * HEIGHT] = {};
    bool dirty = true;

    void clear();
    bool drawSprite(uint8_t x, uint8_t y, std::span<const uint8_t> sprite);
    void render();
};

#endif