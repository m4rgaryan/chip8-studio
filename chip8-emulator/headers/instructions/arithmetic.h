#ifndef CHIP8_ARITHMETIC_INSTRUCTIONS_H
#define CHIP8_ARITHMETIC_INSTRUCTIONS_H
#include "core.h"

CHIP8_STATUS chip8_instruction_add_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_add(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_subtract(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_subtract_reverse(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_add_to_index(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);

#endif