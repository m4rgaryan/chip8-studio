#ifndef CHIP8_INSTRUCTIONS_REGISTRY_H
#define CHIP8_INSTRUCTIONS_REGISTRY_H
#include <stdlib.h>
#include "instructions/arithmetic.h"
#include "instructions/control.h"
#include "instructions/graphics.h"
#include "instructions/io.h"
#include "instructions/logical.h"
#include "instructions/memory.h"

extern const Instruction REGISTRY[];

extern const size_t registry_length;

#endif