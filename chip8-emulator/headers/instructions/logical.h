#ifndef CHIP8_LOGICAL_INSTRUCTIONS_H
#define CHIP8_LOGICAL_INSTRUCTIONS_H
#include "core.h"

CHIP8_STATUS chip8_instruction_skip_equal_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_skip_not_equal_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_skip_equal(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_skip_not_equal(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_bitwise_or(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_bitwise_and(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_bitwise_xor(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_shift_right(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_shift_left(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);

#endif