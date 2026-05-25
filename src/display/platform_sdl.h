/**
 * @file    platform_sdl.h
 * @brief   Contains the function definitions to interact with the display
 *
 * @author  eminkoroglu
*/

#ifndef _PLATFORM_SDL_H
#define _PLATFORM_SDL_H

/* Standard Includes */

/* Module Includes */

/* Platform Includes */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

typedef struct
{
    SDL_Window* window;
    SDL_Renderer* renderer;
} platform_sdl_t;

uint8_t platform_sdl_init();    // constructor 
uint8_t platform_sdl_deinit();  // destructor
void platform_sdl_process_input(chip_8_t* chip, bool* running);
void platform_sdl_draw_display(chip_8_t* chip);


#endif // _PLATFORM_SDL_H