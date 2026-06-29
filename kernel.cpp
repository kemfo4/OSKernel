#include "types.h"
#include "gdt/gdt.h"
#include "interrupts/interrupts.h"
#include "functions/printf/printf.h"
#include "functions/clear/clear.h"

typedef void (*constructor)();
extern "C" constructor start_ctors;
extern "C" constructor end_ctors;

extern "C" void callConstructors() {
    for(constructor* i = &start_ctors; *i != end_ctors; i++)
        (*i)();    
}

extern "C" void kernelMain(void*  multiboot_structure, uint32_t magicnumber) {
    GlobalDescriptorTable gdt;


    clearScreen();

    while(1) {
        printf("Hello World\nWelcome\n");
    }
}