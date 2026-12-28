#include "cpu.hpp"

#include <cstdint>
#include <cstdlib>
#include <ctime>

// Decodifica e executa um opcode CHIP-8 de 16 bits.
//
// O truque do decode: o PRIMEIRO nibble (4 bits altos) diz a família da
// instrução; os demais nibbles são parâmetros. Extrai-se tudo com máscaras:
//
//   opcode D X Y N  ->  DXYN: desenha sprite de N linhas em (VX, VY)
//
//   switch (opcode & 0xF000) escolhe o "case"; x, y, n, nn, nnn são os campos.
void CPU::execute(uint16_t opcode) {
    const uint8_t  x   = (opcode & 0x0F00) >> 8;  // registrador X
    const uint8_t  y   = (opcode & 0x00F0) >> 4;  // registrador Y
    const uint8_t  n   = opcode & 0x000F;         // constante 4 bits
    const uint8_t  nn  = opcode & 0x00FF;         // constante 8 bits
    const uint16_t nnn = opcode & 0x0FFF;         // endereço 12 bits

    switch (opcode & 0xF000) {
        case 0x0000:
            switch (opcode & 0x00FF) {
                case 0xE0: // 00E0 - CLS: limpa a tela
                    display.clear();
                    break;
                case 0xEE: // 00EE - RET: volta de uma sub-rotina
                    regs.SP = (regs.SP - 1) & 0x0F;
                    regs.PC = regs.stack[regs.SP];
                    break;
                default:
                    break; // 0NNN - SYS: ignorado em emuladores modernos
            }
            break;

        case 0x1000: // 1NNN - JP: pula para o endereço NNN
            regs.PC = nnn;
            break;

        case 0x2000: // 2NNN - CALL: chama a sub-rotina em NNN
            regs.stack[regs.SP] = regs.PC;      // guarda o endereço de retorno
            regs.SP = (regs.SP + 1) & 0x0F;
            regs.PC = nnn;
            break;

        case 0x3000: // 3XNN - SE: pula a próxima instrução se VX == NN
            if (regs.V[x] == nn) regs.PC += 2;
            break;

        case 0x4000: // 4XNN - SNE: pula a próxima instrução se VX != NN
            if (regs.V[x] != nn) regs.PC += 2;
            break;

        case 0x5000: // 5XY0 - SE: pula se VX == VY
            if (n == 0 && regs.V[x] == regs.V[y]) regs.PC += 2;
            break;

        case 0x6000: // 6XNN - LD: VX = NN
            regs.V[x] = nn;
            break;

        case 0x7000: // 7XNN - ADD: VX += NN (não mexe em VF)
            regs.V[x] += nn;
            break;

        case 0x8000: // família 8: operações entre VX e VY, escolhidas pelo último nibble
            switch (n) {
                case 0x0: regs.V[x] = regs.V[y]; break;          // 8XY0 - LD  VX = VY
                case 0x1: regs.V[x] |= regs.V[y]; break;         // 8XY1 - OR
                case 0x2: regs.V[x] &= regs.V[y]; break;         // 8XY2 - AND
                case 0x3: regs.V[x] ^= regs.V[y]; break;         // 8XY3 - XOR
                case 0x4: {                                      // 8XY4 - ADD com carry
                    const uint16_t sum = regs.V[x] + regs.V[y];
                    regs.V[0xF] = (sum > 0xFF) ? 1 : 0;          // VF = 1 se "transbordou"
                    regs.V[x] = static_cast<uint8_t>(sum);
                    break;
                }
                case 0x5:                                        // 8XY5 - SUB
                    regs.V[0xF] = (regs.V[x] >= regs.V[y]) ? 1 : 0; // VF = 1 se não houve "empréstimo"
                    regs.V[x] -= regs.V[y];
                    break;
                case 0x6:                                        // 8XY6 - SHR (desloca 1 bit p/ direita)
                    regs.V[0xF] = regs.V[x] & 0x1;               // VF = bit que "caiu" fora
                    regs.V[x] >>= 1;
                    break;
                case 0x7:                                        // 8XY7 - SUBN: VX = VY - VX
                    regs.V[0xF] = (regs.V[y] >= regs.V[x]) ? 1 : 0;
                    regs.V[x] = regs.V[y] - regs.V[x];
                    break;
                case 0xE:                                        // 8XYE - SHL (desloca 1 bit p/ esquerda)
                    regs.V[0xF] = (regs.V[x] & 0x80) ? 1 : 0;
                    regs.V[x] <<= 1;
                    break;
                default: break;
            }
            break;

        case 0x9000: // 9XY0 - SNE: pula se VX != VY
            if (n == 0 && regs.V[x] != regs.V[y]) regs.PC += 2;
            break;

        case 0xA000: // ANNN - LD I, NNN: I = NNN
            regs.I = nnn;
            break;

        case 0xB000: // BNNN - JP V0: pula para NNN + V0
            regs.PC = nnn + regs.V[0];
            break;

        case 0xC000: { // CXNN - RND: VX = número aleatório & NN
            static bool seeded = false;
            if (!seeded) {
                std::srand(static_cast<unsigned>(std::time(nullptr)));
                seeded = true;
            }
            regs.V[x] = static_cast<uint8_t>(std::rand() & nn);
            break;
        }

        case 0xD000: { // DXYN - DRW: desenha na tela um sprite de N bytes
                       // que começa no endereço I, na posição (VX, VY)
            const auto sprite = memory.rMEM(regs.I, regs.I + (n == 0 ? 0 : n - 1));
            regs.V[0xF] = display.drawSprite(regs.V[x], regs.V[y], sprite) ? 1 : 0;
            break;
        }

        case 0xE000: // família E: instruções de teclado
            switch (nn) {
                case 0x9E: // EX9E - SKP: pula se a tecla VX está pressionada
                    if (keypad.isPressed(regs.V[x] & 0xF)) regs.PC += 2;
                    break;
                case 0xA1: // EXA1 - SKNP: pula se a tecla VX NÃO está pressionada
                    if (!keypad.isPressed(regs.V[x] & 0xF)) regs.PC += 2;
                    break;
                default: break;
            }
            break;

        case 0xF000: // família F: timers, memória, fonte, BCD...
            switch (nn) {
                case 0x07: // FX07 - LD VX, DT: VX = valor do delay timer
                    regs.V[x] = regs.DT;
                    break;
                case 0x0A: // FX0A - LD VX, K: espera até alguém apertar uma tecla
                    if (keypad.lastKey >= 0) {
                        regs.V[x] = static_cast<uint8_t>(keypad.lastKey);
                        keypad.lastKey = -1;
                    } else {
                        regs.PC -= 2; // ninguém apertou ainda: repete esta instrução
                    }
                    break;
                case 0x15: // FX15 - LD DT, VX
                    regs.DT = regs.V[x];
                    break;
                case 0x18: // FX18 - LD ST, VX (sound timer)
                    regs.ST = regs.V[x];
                    break;
                case 0x1E: // FX1E - ADD I, VX: I += VX
                    regs.I += regs.V[x];
                    break;
                case 0x29: // FX29 - LD F, VX: I aponta p/ o sprite do dígito VX
                    regs.I = 0x50 + (regs.V[x] & 0xF) * 5;
                    break;
                case 0x33: { // FX33 - LD B, VX: guarda VX em decimal (BCD) em I, I+1, I+2
                    const uint8_t val = regs.V[x];
                    memory.wMEM(regs.I,     val / 100);        // centenas
                    memory.wMEM(regs.I + 1, (val / 10) % 10);  // dezenas
                    memory.wMEM(regs.I + 2, val % 10);         // unidades
                    break;
                }
                case 0x55: // FX55 - LD [I], VX: guarda V0..VX na memória a partir de I
                    for (int i = 0; i <= x; ++i) {
                        memory.wMEM(regs.I + i, regs.V[i]);
                    }
                    break;
                case 0x65: // FX65 - LD VX, [I]: carrega V0..VX da memória a partir de I
                    for (int i = 0; i <= x; ++i) {
                        regs.V[i] = memory.readByte(regs.I + i);
                    }
                    break;
                default: break;
            }
            break;

        default:
            break; // opcode desconhecido: ignora
    }
}