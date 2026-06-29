#include "printf.h"
#include "../clear/clear.h"

void printf(char* text, int16_t posX, int16_t posY) {
    static uint16_t* VideoMemory = (uint16_t*)0xb8000;

    static uint8_t x = 0, y = 0;

    if(posX != -1)
        x = posX;
    
    if(posY != -1)
        y = posY;

    for(int i = 0; text[i]!='\0'; ++i) {
        if(text[i]=='\n'){
            y++;
            x=0;
            continue;
        }

        VideoMemory[80*y+x] = (VideoMemory[80*y+x] & 0xFF00) | text[i];
        x++;

        if(x>=80) {
            y++;
            x=0;
        }

        if(y>=30) {
            clearScreen();
            y=0;
            x=0;
            i--;
        }
    }
}


void printf(char* text, uint8_t bg, uint8_t fg, int16_t posX, int16_t posY) {
    static uint16_t* VideoMemory = (uint16_t*)0xb8000;
    uint8_t color = (bg << 4) | fg;

    static uint8_t x = 0, y = 0;

    if(posX != -1)
        x = posX;
    
    if(posY != -1)
        y = posY;

    for(int i = 0; text[i]!='\0'; ++i) {
        if(text[i]=='\n'){
            y++;
            x=0;
            continue;
        }

        VideoMemory[80*y+x] = (color << 8) | text[i];
        x++;

        if(x>=80) {
            y++;
            x=0;
        }

        if(y>=30) {
            clearScreen();
            y=0;
            x=0;
            i--;
        }
    }
}