#ifndef CHIP8_GRAPHICS_INSTRUCTIONS_H
#define CHIP8_GRAPHICS_INSTRUCTIONS_H
#include "core.h"

CHIP8_STATUS chip8_instruction_clear_display(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_draw_sprite(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);

#endif