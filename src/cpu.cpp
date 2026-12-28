#include "cpu.hpp"

uint16_t CPU::fetch() {
    // Instrução do CHIP-8 tem 2 bytes, byte alto primeiro (big-endian):
    // opcode = (byte[PC] << 8) | byte[PC+1]
    const auto bytes = memory.rMEM(regs.PC, regs.PC + 1);
    if (bytes.size() < 2) {
        return 0x0000; // PC fora da memória: devolve um opcode inofensivo
    }
    const uint16_t opcode = static_cast<uint16_t>((bytes[0] << 8) | bytes[1]);
    regs.PC += 2;
    return opcode;
}

void CPU::tickTimers() {
    if (regs.DT > 0) --regs.DT;
    if (regs.ST > 0) --regs.ST;
}