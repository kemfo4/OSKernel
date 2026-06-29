

#include "clear.h"

void clearScreen() {
    static uint16_t* VideoMemory = (uint16_t*)0xb8000;

    for(int i = 0; i < SCREEN_HEIGHT*SCREEN_WIDTH; i++)
        VideoMemory[i] = (((BACKGROUND << 4) | FOREGROUND)<<8) | ' ';
}