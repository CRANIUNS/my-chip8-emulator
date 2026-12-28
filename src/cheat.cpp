#include "cheat.hpp"
#include "raylib.h"
#include <fstream>
#include <sstream>
#include <iomanip>

Cheat::Cheat(Memory& m, Registers& r, Display& d)
    : memory(m), regs(r), display(d) {
    value = memory.readByte(address);
}

void Cheat::toggle() { active = !active; }

void Cheat::nextAddress() {
    if (++address > 0xFFF) address = 0x000;
    value = memory.readByte(address);
}

void Cheat::prevAddress() {
    if (address-- == 0) address = 0xFFF;
    value = memory.readByte(address);
}

void Cheat::increment() {
    if (!active) return;
    value++;
    memory.wMEM(address, value);
}

void Cheat::decrement() {
    if (!active) return;
    value--;
    memory.wMEM(address, value);
}

void Cheat::setValue(uint8_t val) {
    if (!active) return;
    value = val;
    memory.wMEM(address, value);
}

bool Cheat::loadFromFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) return false;
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        std::istringstream iss(line);
        uint16_t addr;
        uint8_t val;
        std::string addrStr, valStr;
        
        if (iss >> addrStr >> valStr) {
            addr = static_cast<uint16_t>(std::stoul(addrStr, nullptr, 0));
            val = static_cast<uint8_t>(std::stoul(valStr, nullptr, 0));
            memory.wMEM(addr, val);
        }
    }
    return true;
}

void Cheat::render() const {
    if (!active) return;
    
    BeginDrawing();
    DrawRectangle(0, 0, Display::WIDTH * Display::SCALE, 40, Color{0, 0, 0, 180});
    
    DrawText("Cheat/Debug Mode - F1 to close, ARROW to navigate", 10, 5, 10, YELLOW);
    
    std::ostringstream ss;
    ss << "Addr: 0x" << std::hex << std::setw(4) << std::setfill('0') << address 
       << " | Value: 0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(value);
    
    DrawText(ss.str().c_str(), 10, 25, 15, GREEN);
    
    DrawText("[←→] Prev/Next | [+] Increment | [-] Decrement | [ENTER] Set | [F1] Exit", 10, 50, 10, GRAY);
    
    EndDrawing();
}