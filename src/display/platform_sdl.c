/**
 * @file    platform_sdl.c
 * @brief   Implementation of APIs to interact with the display
 * 
 * @author  eminkoroglu
*/

/* Standard Includes */
#include <stdlib.h>
#include <stdint.h>

/* Module includes */
#include "chip8_defines.h"
#include "platform_sdl.h"

/* Platform Includes */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

/* Global Defines */
static SDL_Window* window;
static SDL_Renderer* renderer;

uint8_t platform_sdl_init()
{
    (void) chip;

    const char* app_name = "Chip8_Emulator";
    const char* app_version = "1.0";
    const char* app_identifier = "enk500";

    if (false == SDL_SetAppMetadata(app_name, app_version, app_identifier))
    {
        return SUBSYSTEM_INIT_ERROR;
    }

    if (false == SDL_Init(
        SDL_INIT_AUDIO | SDL_INIT_VIDEO
    ))
    {
        return SUBSYSTEM_INIT_ERROR;
    }

    window = SDL_CreateWindow(
        app_name,
        CHIP_8_DISPLAY_WIDTH * WINDOW_SCALE,
        CHIP_8_DISPLAY_HEIGHT * WINDOW_SCALE,
        0);
    
    if (NULL == window)
    {
        return SUBSYSTEM_INIT_ERROR;
    }

    renderer = SDL_CreateRenderer(window, NULL);
    if (NULL == renderer)
    {
        SDL_DestroyWindow(window);
        SDL_Quit();
        return SUBSYSTEM_INIT_ERROR;
    }

    return OK;
}

void platform_sdl_process_input(chip_8_t* chip, bool* running)
{
    
}

void platform_sdl_draw_display(chip_8_t* chip)
{

}

uint8_t platform_sdl_deinit()
{
    // call SDL_Quit()
}

