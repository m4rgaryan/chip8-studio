#ifndef CHIP8_IO_INSTRUCTIONS_H
#define CHIP8_IO_INSTRUCTIONS_H
#include "core.h"

CHIP8_STATUS chip8_instruction_key_not_pressed(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_key_pressed(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_read_delay_timer(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc); // ?
CHIP8_STATUS chip8_instruction_wait_for_keypress(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc); // ?
CHIP8_STATUS chip8_instruction_set_delay_timer(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc); // ?
CHIP8_STATUS chip8_instruction_set_sound_timer(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc); // ?


#endif