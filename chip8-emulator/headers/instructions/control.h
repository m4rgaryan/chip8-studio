#ifndef CHIP8_CONTROL_INSTRUCTIONS_H
#define CHIP8_CONTROL_INSTRUCTIONS_H
#include "core.h"

CHIP8_STATUS chip8_instruction_return(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_jump_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_call_subroutine(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_jump(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);

#endif