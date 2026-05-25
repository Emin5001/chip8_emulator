/**
 * @file    chip8_defines.h
 * @brief   Contains macros to configure the chip8 emulator
 *
 * @author  eminkoroglu
*/

#ifndef _CHIP_8_DEFINES
#define _CHIP_8_DEFINES

/* General Defines */
#define     CHIP_8_MEMORY_SIZE_BYTES        (4096)  // Self constraint of 4Kbs
#define     CHIP_8_NUMBER_OF_REGS           (16)    // The number of registers we support
#define     CHIP_8_STACK_SIZE               (16)    // This name isn't really correct. We store uint16_t's in our stack, and we can store up to 16 of these uint16_t's, so we have a stack size of 256 bytes
#define     CHIP_8_DISPLAY_WIDTH            (64)    // In pixels
#define     CHIP_8_DISPLAY_HEIGHT           (32)    // In Pixels
#define     ROM_START                       (0x200) // 0x000 --> 0x1FF is reserved for Font
#define     WINDOW_SCALE                    (12)
#define     TIMER_HZ                        (60)
#define     CPU_HZ                          (700)

/* Instruction Defines */
#define     CLEAR_SCREEN                    (0x00E0)
#define     JUMP                            (0x1000)
#define     SET_REGISTER                    (0x6000)
#define     ADD_TO_REGISTER                 (0x7000)
#define     SET_INDEX_REGISTER              (0xA000)
#define     DRAW                            (0xD000)

/* Error Defines */
#define     OK                              (0)
#define     NULL_INPUT                      (1)
#define     GENERAL_ERROR                   (2)
#define     MEMORY_ERROR                    (3)
#define     SUBSYSTEM_INIT_ERROR            (4)

#endif // _CHIP_8_DEFINES