/* Standard Includes */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

/* Module Includes */
#include "chip8.h"
#include "chip8_defines.h"

/* Static Function Forward Declarations */
static uint8_t chip8_load_rom(chip_8_t* chip, const char* rom_filename);
static void cpu_set_register(chip_8_t* chip, uint16_t instr);
static void cpu_add_to_register(chip_8_t* chip, uint16_t instr);
static void cpu_set_idx_register(chip_8_t* chip, uint16_t instr);
static void cpu_jump(chip_8_t* chip, uint16_t instr);
static void cpu_clear_screen(chip_8_t* chip);
static void cpu_handle_delay_timer(chip_8_t* chip);
static void cpu_handle_sound_timer(chip_8_t* chip);

uint8_t cpu_init(chip_8_t* chip, const char* rom_filename)
{
    uint8_t ret = chip8_load_rom(chip, rom_filename);
    if (OK != ret)
    {
        // error handling
    }
}

/**
 * @brief   Handles the CPU cycle of fetch -> decode -> execute
*/
uint8_t cpu_cycle(chip_8_t* chip)
{
    // fetch the current instruction
    uint16_t opcode = (chip->memory[chip->PC] << 8) | (chip->memory[chip->PC + 1]);

    chip->PC += 2;

    if (opcode == CLEAR_SCREEN)
    {
        // special case
        cpu_clear_screen(chip);
        return;
    }

    // decode loop
    // execute loop
    switch (opcode & 0xF000)
    {
        case JUMP:
            // jump
            cpu_jump(chip, opcode);
            break;
        
        case SET_REGISTER:
            // set register
            cpu_set_register(chip, opcode);
            break;
        
        case ADD_TO_REGISTER:
            // add to register
            cpu_add_to_register(chip, opcode);
            break;
        
        case SET_INDEX_REGISTER:
            // set index register
            cpu_set_idx_register(chip, opcode);
            break;

        case DRAW:
            // draw
            cpu_draw_sprite(chip, opcode);
            break;

        default:
            fprintf(stderr, "DECODING ERROR: %x instruction is not supported!", opcode);
    }
}

/**
 * @brief   Loads the ROM file into chip_8 emulators memory
*/
static uint8_t chip8_load_rom(
    chip_8_t* chip,
    const char* rom_filename)
{
    if (NULL == rom_filename)
    {
        return NULL_INPUT;
    } 

   FILE *file = fopen(rom_filename, "rb");
    if (!file)
    {
        return GENERAL_ERROR;
    }

   fseek(file, 0, SEEKEND);
   long rom_size = ftell(file);
   rewind(file);

   if (ROM_START + rom_size > CHIP_8_MEMORY_SIZE_BYTES)
   {
        fclose(file);
   }

   size_t bytes_read = fread(
        &(chip->memory[ROM_START]),
        1,
        rom_size,
        file);
    
    if (bytes_read != rom_size)
    {
        fclose(file);
        return GENERAL_ERROR;
    }

    fclose(file);

    chip->PC = ROM_START;
    
    return OK;
}

/**
 * @brief   Sets the passed in register in memory
*/
static void cpu_set_register(chip_8_t* chip, uint16_t instr)
{
    if (NULL == chip)
    {
        // programming error
        return;
    }

    uint8_t reg = (instr & 0x0F00) >> 8;
    uint8_t val = instr & 0x00FF;

    chip->V[reg] = val;
}

/**
 * @brief   Adds a value to the register passed in
*/
static void cpu_add_to_register(chip_8_t* chip, uint16_t instr)
{
    if (NULL == chip)
    {
        // programming error
        return;
    }

    uint8_t reg = (instr & 0x0F00) >> 8;
    uint8_t val = instr & 0x00FF;

    chip->V[reg] += val;
}

/**
 * @brief   Sets the index register (I) to the value passed in the command
*/
static void cpu_set_idx_register(chip_8_t* chip, uint16_t instr)
{
    if (NULL == chip)
    {
        // programming error
        return;
    }

    uint16_t val = instr & 0x0FFF;
    chip->I = val;
}

/** 
 * @brief   Sets the PC to the given address value
*/
static void cpu_jump(chip_8_t* chip, uint16_t instr)
{
    if (NULL == chip)
    {
        // programming error
        return;
    }

    uint16_t val = instr & 0x0FFF;
    chip->PC = val;
}

/**
 * @brief   Clears the chip->display argument
*/
static void cpu_clear_screen(chip_8_t* chip)
{
    if (NULL == chip)
    {
        // programming error
        return;
    }

    memset(
        chip->display,
        0,
        sizeof(chip->display)
    );
}

/**
 * @brief   Draws the sprite
*/
void cpu_draw_sprite(chip_8_t* chip, uint16_t instr)
{
    // todo...
}

/**
 * @brief   Update the internal timers of the chip
*/
void cpu_update_timers(chip_8_t* chip)
{
    if (NULL == chip)
    {
        // programming error
        return;
    }

    cpu_handle_delay_timer(chip);
    cpu_handle_sound_timer(chip);
}

/**
 * @brief   Handle the delay timer
*/
static void cpu_handle_delay_timer(chip_8_t* chip)
{
    if (NULL == chip)
    {
        // programming error
        return;
    }

    if (chip->timers.delay_timer > 0)
    {
        chip->timers.delay_timer--;
    }

    return;
}

/**
 * @brief   Handle the sound timer
*/
static void cpu_handle_sound_timer(chip_8_t* chip)
{
    if (NULL == chip)
    {
        // programming error
        return;
    }

    if (chip->timers.sound_timer > 0)
    {
        chip->timers.sound_timer--;
        // TODO: make it beep
    }

    return;
}