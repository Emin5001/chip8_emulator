/**
 * @file    chip8.h
 * @brief   Contains the struct that represents a chip8 emulator object
 *
 * @author  eminkoroglu
*/

#ifndef _CHIP_8_H
#define _CHIP_8_H

/* Standard Includes*/

/* Module Includes */
#include "chip8_defines.h"

typedef struct
{
    uint8_t memory[CHIP_8_MEMORY_SIZE_BYTES];
    uint8_t V[CHIP_8_NUMBER_OF_REGS];           // V0-VF
    uint16_t I;                                 // Index register
    uint16_t PC;                                // Program counter
    uint16_t stack[CHIP_8_STACK_SIZE];          // Honestly its not being used right now... I should use this in the future
    uint8_t SP;                                 // Stack pointer
    struct 
    {
        uint8_t delay_timer;
        uint8_t sound_timer;
    } timers;

    uint8_t display[CHIP_8_DISPLAY_WIDTH * CHIP_8_DISPLAY_HEIGHT];
    uint8_t keys[16];                           // Keypad state
} chip_8_t;

#endif // _CHIP_8_H