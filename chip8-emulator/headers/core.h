#ifndef CHIP8_CORE_H
#define CHIP8_CORE_H
#include <stdint.h>

#define MEMORY_SIZE 4096

#define STACK_SIZE 16
#define REGISTERS_SIZE 16
#define KEYPAD_SIZE 16

#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 32

#define CHIP8_FONT_START 0x050
#define CHIP8_FONT_GLYPH_SIZE 5


typedef struct CHIP8 {
    uint8_t memory[MEMORY_SIZE];

    // Program Counter
    uint16_t pc;

    // Index Register
    uint16_t ir;

    uint16_t stack[STACK_SIZE];
    // Stack Pointer
    uint16_t sp;

    uint8_t registers[REGISTERS_SIZE];
    uint8_t display[DISPLAY_WIDTH * DISPLAY_HEIGHT];
    uint8_t keypad[KEYPAD_SIZE];

    uint8_t delay_timer;
    uint8_t sound_timer;
} CHIP8;

typedef enum CHIP8_STATUS {
    CHIP8_OK = 0,
    CHIP8_INVALID_OPCODE,
    CHIP8_STACK_OVERFLOW,
    CHIP8_STACK_UNDERFLOW,
    CHIP8_MEMORY_ERROR,
    CHIP8_WAITING_FOR_KEY
} CHIP8_STATUS;

typedef struct Instruction {
    uint16_t mask;
    uint16_t pattern;
    CHIP8_STATUS (*operation)(CHIP8*, uint16_t, uint16_t*);
} Instruction;

#endif