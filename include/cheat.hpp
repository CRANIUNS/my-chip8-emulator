#ifndef CHEAT8_CHEAT_HPP
#define CHEAT8_CHEAT_HPP

#include "display.hpp"
#include "memory.hpp"
#include "registers.hpp"
#include <cstdint>

class Cheat {
private:
    Memory& memory;
    Registers& regs;
    Display& display;
    
    uint16_t address{0x200};
    uint8_t value{0};
    bool active{false};
    
public:
    Cheat(Memory& m, Registers& r, Display& d);
    
    void toggle();
    void nextAddress();
    void prevAddress();
    void increment();
    void decrement();
    void setValue(uint8_t val);
    bool isActive() const { return active; }
    uint16_t getAddress() const { return address; }
    uint8_t getCurrentValue() const { return value; }
    
    bool loadFromFile(const std::string& filepath);
    void render() const;
};

#endif