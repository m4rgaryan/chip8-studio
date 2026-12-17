#include "instructions/arithmetic.h"

CHIP8_STATUS chip8_instruction_add_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t nn = opcode & 0x00FF;

    chip8->registers[x] = (uint8_t)(chip8->registers[x] + nn);

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_add(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    uint8_t vx = chip8->registers[x];
    uint8_t vy = chip8->registers[y];

    uint16_t sum = (uint16_t)(vx + vy);

    chip8->registers[x] = (uint8_t)sum;
    chip8->registers[0xF] = (sum > 0xFF) ? 1 : 0;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_subtract(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    uint8_t vx = chip8->registers[x];
    uint8_t vy = chip8->registers[y];

    uint8_t result = (uint8_t)(vx - vy);
    uint8_t no_borrow = (vx >= vy) ? 1 : 0;

    chip8->registers[x] = result;
    chip8->registers[0xF] = no_borrow;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_subtract_reverse(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{

    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    uint8_t vx = chip8->registers[x];
    uint8_t vy = chip8->registers[y];

    chip8->registers[x] = (uint8_t)(vy - vx);
    chip8->registers[0xF] = (vy >= vx) ? 1 : 0;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_add_to_index(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    chip8->ir += chip8->registers[x];

    return CHIP8_OK;
}