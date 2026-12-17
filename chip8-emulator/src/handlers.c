#include <string.h>
#include <stdio.h>
#include "handlers.h"
#include "instructions_registry.h"

const uint8_t CHIP8_FONT[] = {
    // 0
    0xF0, 0x90, 0x90, 0x90, 0xF0,

    // 1
    0x20, 0x60, 0x20, 0x20, 0x70,

    // 2
    0xF0, 0x10, 0xF0, 0x80, 0xF0,

    // 3
    0xF0, 0x10, 0xF0, 0x10, 0xF0,

    // 4
    0x90, 0x90, 0xF0, 0x10, 0x10,

    // 5
    0xF0, 0x80, 0xF0, 0x10, 0xF0,

    // 6
    0xF0, 0x80, 0xF0, 0x90, 0xF0,

    // 7
    0xF0, 0x10, 0x20, 0x40, 0x40,

    // 8
    0xF0, 0x90, 0xF0, 0x90, 0xF0,

    // 9
    0xF0, 0x90, 0xF0, 0x10, 0xF0,

    // A
    0xF0, 0x90, 0xF0, 0x90, 0x90,

    // B
    0xE0, 0x90, 0xE0, 0x90, 0xE0,

    // C
    0xF0, 0x80, 0x80, 0x80, 0xF0,

    // D
    0xE0, 0x90, 0x90, 0x90, 0xE0,

    // E
    0xF0, 0x80, 0xF0, 0x80, 0xF0,

    // F
    0xF0, 0x80, 0xF0, 0x80, 0x80
};

static CHIP8_STATUS chip8_fetch(CHIP8 *chip8, uint16_t *opcode)
{
    if(chip8->pc >= MEMORY_SIZE - 1)
        return CHIP8_MEMORY_ERROR;

    uint8_t high = chip8->memory[chip8->pc];
    uint8_t low = chip8->memory[chip8->pc + 1];

    *opcode = ((uint16_t) high << 8) | low;
        
    return CHIP8_OK;
}

static CHIP8_STATUS chip8_execute(CHIP8 *chip8, uint16_t opcode, uint16_t *next_pc)
{
    for(size_t i = 0; i < registry_length; i++)
    {
        const Instruction *current_instruction = &REGISTRY[i];
        if((opcode & current_instruction->mask) == current_instruction->pattern)
        {
            CHIP8_STATUS status = current_instruction->operation(chip8, opcode, next_pc);
            return status;
        }
    }

    return CHIP8_INVALID_OPCODE;
}

void chip8_init(CHIP8 *chip8)
{    
    memset(chip8, 0, sizeof(*chip8));

    memcpy(
        &chip8->memory[CHIP8_FONT_START],
        CHIP8_FONT,
        sizeof(CHIP8_FONT)
    );

    chip8->pc = 0x200;
}

bool chip8_load_rom(CHIP8 *chip8, const char *path)
{
    FILE *file = fopen(path, "rb");

    if(file == NULL) {
        perror("Error openning file!");
        return false;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fprintf(stderr, "fseek failed!\n");
        fclose(file);
        return false;
    }

    long size = ftell(file);

    if(size == 0) {
        fprintf(stderr, "ROM file is empty!\n");
        fclose(file);
        return false;
    }
    else if(size < 0) {
        fprintf(stderr, "ftell failed!\n");
        fclose(file);
        return false;
    }
    else if(size > MEMORY_SIZE - 0x200) {
        fprintf(stderr, "ROM is too large!\n");
        fclose(file);
        return false;
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        fprintf(stderr, "fseek failed!\n");
        fclose(file);
        return false;
    }

    size_t bytes_read = fread(
        &chip8->memory[0x200],
        1,
        size,
        file
    );

    if (bytes_read != (size_t)size) {
        fprintf(stderr, "Failed to read ROM completely!\n");
        fclose(file);
        return false;
    }

    fclose(file);
    return true;
}

CHIP8_STATUS chip8_step(CHIP8 *chip8)
{
    uint16_t current_opcode;
    uint16_t next_pc = chip8->pc + 2;
    
    CHIP8_STATUS fetch_status = chip8_fetch(chip8, &current_opcode);
    if(fetch_status != CHIP8_OK)
    {
        return fetch_status;
    }

    CHIP8_STATUS status = chip8_execute(chip8, current_opcode, &next_pc);
    if(status == CHIP8_OK)
    {
        chip8->pc = next_pc;
    }

    return status;
}

void chip8_tick_timers(CHIP8 *chip8)
{
    if (chip8->delay_timer > 0)
        chip8->delay_timer--;

    if (chip8->sound_timer > 0)
        chip8->sound_timer--;
}

void chip8_set_key(CHIP8 *chip8, uint8_t key, bool pressed)
{
    if (key >= KEYPAD_SIZE)
        return;

    chip8->keypad[key] = pressed ? 1 : 0;
}