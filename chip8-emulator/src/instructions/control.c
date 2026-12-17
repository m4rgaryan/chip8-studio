#include "instructions/control.h"

CHIP8_STATUS chip8_instruction_return(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    if(chip8->sp == 0)
    {
        return CHIP8_STACK_UNDERFLOW;
    }

    chip8->sp--;
    
    *next_pc = chip8->stack[chip8->sp];

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_jump_immediate(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint16_t address = opcode & 0x0FFF;
    *next_pc = address;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_call_subroutine(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    if(chip8->sp >= STACK_SIZE)
        return CHIP8_STACK_OVERFLOW;

    uint16_t address = opcode & 0x0FFF;

    chip8->stack[chip8->sp] = chip8->pc + 2;
    chip8->sp++;

    *next_pc = address;

    return CHIP8_OK;
}

CHIP8_STATUS chip8_instruction_jump(CHIP8* chip8, uint16_t opcode, uint16_t* next_pc)
{
    uint16_t address = opcode & 0x0FFF;
    
    *next_pc = address + chip8->registers[0];

    return CHIP8_OK;
}