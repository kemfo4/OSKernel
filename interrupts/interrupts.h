#ifndef __INTERRUPTS_H
#define __INTERRUPTS_H

#include "../types.h"
#include "../gdt/gdt.h"

    class InterruptManager {
        protected:

        struct GateDescriptor {
            uint16_t handlerAddressLowBits;
            uint16_t gdt_codeSegmentSelector;
            uint8_t reserved;
            uint8_t access;
            uint16_t handlerAddressHighBits;

        } __attribute__((packed));

        static GateDescriptor interruptDescriptorTable[256];

        struct interruptDescriptorTablePointer {
            uint16_t size;
            void *pointer;
        } __attribute__((packed));

        static void SetInterruptDescriptorTableEntry(
            uint8_t interruptNumber,
            uint16_t gdt_codeSegmentSelectorOffset,
            void (*handler)(),
            uint8_t DescriptorPrivilegeLevel,
            uint8_t DescriptorType
        );

        public:

            InterruptManager(GlobalDescriptorTable* gdt);
            ~InterruptManager();

            void Activate();

            static uint32_t handleInterrupt(uint8_t interruptNumber, uint32_t esp);

            static void ignoreInterruptRequest();
            static void handleInterruptRequest0x00();
            static void handleInterruptRequest0x01();
    } __attribute__((packed));

#endif