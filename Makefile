GPPPARAMS = -m32 -fno-use-cxa-atexit -fno-stack-protector -nostdlib -fno-builtin -fno-rtti -fno-exceptions -fno-leading-underscore
ASPARAMS = -ffreestanding -nostdlib -m32
LDPARAMS = -melf_i386

objects = loader.o kernel.o gdt/gdt.o functions/printf/printf.o functions/clear/clear.o port/port.o interrupts/interrupts.o interrupts/interruptstubs.o

.PHONY: clean

%.o: %.cpp
	g++ $(GPPPARAMS) -o $@ -c $<

%.o: %.s
	gcc $(ASPARAMS) -c $< -o $@

mykernel.bin: linker.ld $(objects)
	ld $(LDPARAMS) -T $< -o $@ $(objects)
	

mykernel.iso: mykernel.bin
	rm -fr iso
	mkdir iso
	mkdir iso/boot
	mkdir iso/boot/grub
	cp $< iso/boot/
	echo 'set timeout=0' > iso/boot/grub/grub.cfg
	echo 'set default=0' >> iso/boot/grub/grub.cfg
	echo '' >> iso/boot/grub/grub.cfg
	echo 'menuentry "My OS" {' >> iso/boot/grub/grub.cfg
	echo '	multiboot /boot/mykernel.bin' >> iso/boot/grub/grub.cfg
	echo '	boot' >> iso/boot/grub/grub.cfg
	echo '}' >> iso/boot/grub/grub.cfg
	grub-mkrescue --output=$@ iso

clean:
	rm -fr iso out
	rm -fr $(objects)
	rm mykernel.bin