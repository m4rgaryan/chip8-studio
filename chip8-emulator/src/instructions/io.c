#include "instructions/io.h"

CHIP8_STATUS chip8_instruction_key_not_pressed(
    CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t key = chip8->registers[x];

    if (key >= KEYPAD_SIZE || chip8->keypad[key] == 0)
    {
        *next_pc += 2;
    }

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_key_pressed(
    CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t key = chip8->registers[x];

    if (key < KEYPAD_SIZE && chip8->keypad[key] != 0)
    {
        *next_pc += 2;
    }

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_read_delay_timer(
    CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{

    uint8_t x = (opcode & 0x0F00) >> 8;

    chip8->registers[x] = chip8->delay_timer;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_wait_for_keypress(
    CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{

    uint8_t x = (opcode & 0x0F00) >> 8;

    for (uint8_t key = 0; key < KEYPAD_SIZE; key++)
    {
        if (chip8->keypad[key] != 0)
        {
            chip8->registers[x] = key;
            return CHIP8_OK;
        }
    }

    return CHIP8_WAITING_FOR_KEY;
}

CHIP8_STATUS chip8_instruction_set_delay_timer(
    CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    (void)next_pc;

    uint8_t x = (opcode & 0x0F00) >> 8;

    chip8->delay_timer = chip8->registers[x];

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_set_sound_timer(
    CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint8_t x = (opcode & 0x0F00) >> 8;

    chip8->sound_timer = chip8->registers[x];

    return CHIP8_OK;
}