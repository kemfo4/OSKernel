#ifndef __PRINTF_H
#define __PRINTF_H

#include "../../types.h"

void printf(char* text, int16_t posX = -1, int16_t posY = -1); // text bez kolorów
void printf(char* text, uint8_t bg, uint8_t fg, uint16_t posX = -1, uint16_t posY = -1); // tekst z kolorem

#endif