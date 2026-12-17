#ifndef CHIP8_HANDLERS_H
#define CHIP8_HANDLERS_H
#include <stdbool.h>
#include "core.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const uint8_t CHIP8_FONT[80];

void chip8_init(CHIP8 *chip8);
bool chip8_load_rom(CHIP8 *chip8, const char *path);

CHIP8_STATUS chip8_step(CHIP8 *chip8);
void chip8_tick_timers(CHIP8 *chip8);

void chip8_set_key(CHIP8 *chip8, uint8_t key, bool pressed);

#ifdef __cplusplus
}
#endif
#endif