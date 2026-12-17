#include "instructions/logical.h"

CHIP8_STATUS chip8_instruction_skip_equal_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t nn = opcode & 0x00FF;

    if(chip8->registers[x] == nn)
    {
        *next_pc += 2;
    }

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_skip_not_equal_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t nn = opcode & 0x00FF;

    if(chip8->registers[x] != nn)
    {
        *next_pc += 2;
    }

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_skip_equal(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    if(chip8->registers[x] == chip8->registers[y])
    {
        *next_pc += 2;
    }

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_skip_not_equal(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    if(chip8->registers[x] != chip8->registers[y])
    {
        *next_pc += 2;
    }

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_bitwise_or(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    chip8->registers[x] |= chip8->registers[y];

    return CHIP8_OK;   
}

CHIP8_STATUS chip8_instruction_bitwise_and(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    chip8->registers[x] &= chip8->registers[y];

    return CHIP8_OK;

}

CHIP8_STATUS chip8_instruction_bitwise_xor(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    chip8->registers[x] ^= chip8->registers[y];

    return CHIP8_OK;
   
}

CHIP8_STATUS chip8_instruction_shift_right(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    uint8_t vy = chip8->registers[y];

    uint8_t flag = vy & 0x01;
    uint8_t result = vy >> 1;

    chip8->registers[x] = result;
    chip8->registers[0xF] = flag;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_shift_left(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;

    uint8_t vy = chip8->registers[y];

    uint8_t flag = (vy & 0x80) >> 7;
    uint8_t result = (uint8_t)(vy << 1);

    chip8->registers[x] = result;
    chip8->registers[0xF] = flag;

    return CHIP8_OK;
}
