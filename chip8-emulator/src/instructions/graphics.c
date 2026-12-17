#include "instructions/graphics.h"
#include <string.h>

CHIP8_STATUS chip8_instruction_clear_display(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    memset(chip8->display, 0, sizeof(chip8->display));

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_draw_sprite(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t height = opcode & 0x000F;

    uint8_t start_x = chip8->registers[x] % DISPLAY_WIDTH;
    uint8_t start_y = chip8->registers[y] % DISPLAY_HEIGHT;

    if ((uint32_t)chip8->ir + height > MEMORY_SIZE)
    {
        return CHIP8_MEMORY_ERROR;
    }

    chip8->registers[0xF] = 0;

    for (uint8_t row = 0; row < height; row++)
    {
        uint8_t sprite = chip8->memory[chip8->ir + row];

        for (uint8_t col = 0; col < 8; col++)
        {
            if ((sprite & (0x80u >> col)) == 0)
            {
                continue;
            }

            uint8_t screen_x = (start_x + col) % DISPLAY_WIDTH;
            uint8_t screen_y = (start_y + row) % DISPLAY_HEIGHT;

            uint16_t index = screen_y * DISPLAY_WIDTH + screen_x;

            if (chip8->display[index] != 0)
            {
                chip8->registers[0xF] = 1;
            }

            chip8->display[index] ^= 1;
        }
    }

    return CHIP8_OK;
}