/**
 * @file    cpu.h
 * @brief   TODO
 *
 * @author  eminkoroglu
*/

#ifndef _CPU_H;
#define _CPU_H;

/* Standard Includes */
#include <stdint.h>

/* Module includes */
#include "chip8.h"

uint8_t cpu_init(chip_8_t* chip, const char* rom_filename);
uint8_t cpu_cycle(chip_8_t* chip);
void    cpu_update_timers(chip_8_t* chip);

#endif // _CPU_H