/* Standard Includes */
#include <stdint.h>
#include <stdlib.h>

/* Module Includes */
#include "chip8_defines.h"
#include "chip8.h"
#include "cpu.h"
#include "platform_sdl.h"

int main(int argc, char** argv)
{
    // handle CLI args
    // make a function, pull_in_cli_args and pass in filename as a ptr
    const char* filename; // Pull this in from CLI args

    chip_8_t* chip8 = calloc(1, sizeof(chip_8_t));

    uint8_t ret = cpu_init(chip8, filename);
    if (OK != ret)
    {
        return ret;
    }

    ret = platform_sdl_init();
    if (OK != ret)
    {
        return ret;
    }

    bool running = true;
    const double CPU_INTERVAL   = 1 / CPU_HZ;
    const double TIMER_INTERVAL = 1 / TIMER_HZ;

    uint64_t prev_counter = SDL_GetPerformanceCounter();
    const uint64_t freq         = SDL_GetPerformanceFrequency();

    double cpu_accumulator   = 0.0;
    double timer_accumulator = 0.0;

    while (running)
    {
        uint64_t current_counter = SDL_GetPerformanceCounter();
        double elapsed = (double) (current_counter - prev_counter) / (double) (freq);

        prev_counter = current_counter;

        cpu_accumulator   += elapsed;
        timer_accumulator += elapsed;

        platform_sdl_process_input(chip8, &running);

        while (cpu_accumulator > CPU_INTERVAL)
        {
            // throttle the chip8 emulator to 700Hz
            cpu_cycle(chip8);
            cpu_accumulator -= CPU_INTERVAL;
        }

        while (timer_accumulator > TIMER_INTERVAL)
        {
            // throttle the chip8 emulator to 60hz for timer updates
            cpu_update_timers(chip8);
            timer_accumulator -= TIMER_INTERVAL;
        }

        platform_sdl_draw_display(chip8);

        SDL_Delay(1);
    }

    platform_sdl_deinit();
    free(chip8);

    return OK;
}