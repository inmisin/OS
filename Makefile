# OS projesi derleme dosyası (WSL'de, bu klasörün içinde çalıştır)
#   make        → her şeyi derle (build/disk.img)
#   make run    → derle ve QEMU ile başlat
#   make debug  → QEMU monitörü terminalde açık başlat (info registers, xp/8xb 0xb8000 ...)
#   make clean  → build/ klasörünü temizle

BUILD   := build

CC      := gcc
AS      := nasm
LD      := ld
QEMU    := qemu-system-i386

CFLAGS  := -m32 -ffreestanding -fno-pic -fno-pie -fno-stack-protector -nostdlib -Wall
LDFLAGS := -m elf_i386 -T os.lds --oformat binary

# kernel/ altındaki bütün .c dosyaları otomatik bulunur (kernel/func/ dahil)
C_SRC   := $(shell find kernel -name "*.c")
C_OBJ   := $(patsubst %.c,$(BUILD)/%.o,$(C_SRC))

# bootloader kaç sektör okuyorsa (boot/bootloader.asm içindeki "mov al, N") ona eşitle
KERNEL_SECTORS := 5

.PHONY: all run debug clean

all: $(BUILD)/disk.img

# 1.44 MB disket: 1. sektör bootloader, 2. sektörden itibaren kernel
$(BUILD)/disk.img: $(BUILD)/bootloader.bin $(BUILD)/kernel.bin
	@size=$$(stat -c %s $(BUILD)/kernel.bin); max=$$(( $(KERNEL_SECTORS) * 512 )); \
	if [ $$size -gt $$max ]; then \
		echo "HATA: kernel.bin $$size bayt ama bootloader yalnız $$max bayt okuyor."; \
		echo "      boot/bootloader.asm içindeki 'mov al, N' ve KERNEL_SECTORS değerini artır."; \
		exit 1; \
	fi
	dd if=/dev/zero of=$@ bs=512 count=2880 status=none
	dd if=$(BUILD)/bootloader.bin of=$@ conv=notrunc status=none
	dd if=$(BUILD)/kernel.bin of=$@ bs=512 seek=1 conv=notrunc status=none
	@echo "Hazır: $@"

$(BUILD)/bootloader.bin: boot/bootloader.asm | $(BUILD)
	$(AS) -f bin $< -o $@


$(BUILD)/kernel.bin: $(BUILD)/entry.o $(BUILD)/interrupts.o $(C_OBJ) os.lds
	$(LD) $(LDFLAGS) $(BUILD)/entry.o $(BUILD)/interrupts.o $(C_OBJ) -o $@

$(BUILD)/entry.o: kernel/entry.asm | $(BUILD)
	$(AS) -f elf32 $< -o $@

$(BUILD)/interrupts.o: kernel/interrupts.asm | $(BUILD)
	$(AS) -f elf32 $< -o $@


# kernel/x.c → build/kernel/x.o (alt klasörler de korunur)
$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $@

run: all
	$(QEMU) -fda $(BUILD)/disk.img -boot a

debug: all
	$(QEMU) -fda $(BUILD)/disk.img -boot a -monitor stdio

clean:
	rm -rf build/
