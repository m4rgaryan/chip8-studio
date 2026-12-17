#include <stdlib.h>
#include "instructions/memory.h"

CHIP8_STATUS chip8_instruction_write_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode >> 8) & 0x0F;
    uint8_t nn = opcode & 0x00FF;

    chip8->registers[x] = nn;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_write(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode >> 8) & 0x0F;
    uint8_t y = (opcode >> 4) & 0x0F;

    chip8->registers[x] = chip8->registers[y];

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_set_ir_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    chip8->ir = opcode & 0x0FFF;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_random(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode >> 8) & 0x0F;
    uint8_t nn = opcode & 0x00FF;

    uint8_t random_byte = (uint8_t)(rand() & 0xFF);

    chip8->registers[x] = random_byte & nn;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_font_address(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode >> 8) & 0x0F;
    uint8_t digit = chip8->registers[x] & 0x0F;

    chip8->ir = CHIP8_FONT_START
              + digit * CHIP8_FONT_GLYPH_SIZE;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_store_bcd(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode >> 8) & 0x0F;

    if ((uint32_t)chip8->ir + 3u > MEMORY_SIZE)
    {
        return CHIP8_MEMORY_ERROR;
    }

    uint8_t value = chip8->registers[x];

    chip8->memory[chip8->ir] = value / 100;
    chip8->memory[chip8->ir + 1] = (value / 10) % 10;
    chip8->memory[chip8->ir + 2] = value % 10;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_store_registers(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{

    uint8_t x = (opcode >> 8) & 0x0F;

    if ((uint32_t)chip8->ir + x + 1u > MEMORY_SIZE)
    {
        return CHIP8_MEMORY_ERROR;
    }

    for (uint8_t reg = 0; reg <= x; reg++)
    {
        chip8->memory[chip8->ir + reg] =
            chip8->registers[reg];
    }

    chip8->ir += x + 1;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_load_registers(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode >> 8) & 0x0F;

    if ((uint32_t)chip8->ir + x + 1u > MEMORY_SIZE)
    {
        return CHIP8_MEMORY_ERROR;
    }

    for (uint8_t reg = 0; reg <= x; reg++)
    {
        chip8->registers[reg] = chip8->memory[chip8->ir + reg];
    }

    chip8->ir += x + 1;

    return CHIP8_OK;
}
