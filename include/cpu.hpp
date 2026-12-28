#ifndef CHEAT8_CPU_HPP
#define CHEAT8_CPU_HPP

#include "display.hpp"
#include "keypad.hpp"
#include "memory.hpp"
#include "registers.hpp"
#include <cstdint>

// O processador do CHIP-8: guarda o estado (registradores) e sabe
// buscar (fetch) e executar (execute) cada instrução de 16 bits.
class CPU {
    Registers regs;
    Memory&   memory;
    Display&  display;
    Keypad&   keypad;

public:
    explicit CPU(Memory& mem, Display& disp, Keypad& keys)
        : memory(mem), display(disp), keypad(keys) {}

    // Busca a instrução de 2 bytes apontada por PC e avança PC += 2
    uint16_t fetch();

    // Decodifica e executa uma instrução de 16 bits
    void execute(uint16_t opcode);

    // Decrementa DT e ST — deve ser chamado 60 vezes por segundo
    void tickTimers();

    Registers& getRegisters() { return regs; }
    const Registers& getRegisters() const { return regs; }
};

#endif