#ifndef CHIP8_MEMORY_INSTRUCTIONS_H
#define CHIP8_MEMORY_INSTRUCTIONS_H
#include "core.h"

CHIP8_STATUS chip8_instruction_write_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_write(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_set_ir_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_random(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc);
CHIP8_STATUS chip8_instruction_font_address(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc); // ?
CHIP8_STATUS chip8_instruction_store_bcd(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc); // ?
CHIP8_STATUS chip8_instruction_store_registers(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc); // ?
CHIP8_STATUS chip8_instruction_load_registers(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc); // ?

#endif