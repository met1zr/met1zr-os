# ===== met1zr-os Makefile (i686, GRUB/Multiboot2) =====

# --- Tools ---
CC      := i686-elf-gcc
AS      := nasm
QEMU    := qemu-system-i386

# --- Directories ---
SRC_DIR   := src
INC_DIR   := $(SRC_DIR)/kernel/include
BUILD_DIR := build
ISO_DIR   := $(BUILD_DIR)/isodir

# --- Flags ---
CFLAGS  := -std=gnu11 -ffreestanding -fno-stack-protector -fno-pic \
           -O2 -g -Wall -Wextra -MMD -MP -I$(INC_DIR)
ASFLAGS := -f elf32 -g -F dwarf
LDFLAGS := -T linker.ld -ffreestanding -nostdlib -n
LDLIBS  := -lgcc

# --- Sources / objects ---
ASM_SRC := $(shell find $(SRC_DIR) -name '*.asm')
C_SRC   := $(shell find $(SRC_DIR) -name '*.c')
OBJ     := $(ASM_SRC:$(SRC_DIR)/%.asm=$(BUILD_DIR)/%.asm.o) \
           $(C_SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.c.o)
DEP     := $(OBJ:.o=.d)

KERNEL  := $(BUILD_DIR)/kernel.elf
ISO     := $(BUILD_DIR)/met1zr-os.iso

GRUB_CFG := $(SRC_DIR)/boot/grub.cfg

# --- GTK theme ---
GTK_THEME := GTK_THEME=Adwaita:dark

# --- Default target ---
all: $(ISO)

# --- Compile ---
$(BUILD_DIR)/%.asm.o: $(SRC_DIR)/%.asm
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD_DIR)/%.c.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# --- Link ---
$(KERNEL): $(OBJ) linker.ld
	$(CC) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)
	@grub-file --is-x86-multiboot2 $@ \
		&& echo "[ok] Multiboot2 header found" \
		|| (echo "[error] Multiboot2 header NOT found"; exit 1)

# --- ISO ---
$(ISO): $(KERNEL) $(GRUB_CFG)
	@mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf
	cp $(GRUB_CFG) $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $@ $(ISO_DIR)

# --- Run ---
run: $(ISO)
	 $(GTK_THEME) $(QEMU) -cdrom $< -m 128M -no-reboot -no-shutdown \
		-d int,cpu_reset -D $(BUILD_DIR)/qemu.log

# Start paused and wait for GDB on :1234
# In another terminal: gdb build/kernel.elf -ex "target remote :1234"
debug: $(ISO)
	$(GTK_THEME) $(QEMU) -cdrom $< -m 128M -no-reboot -no-shutdown -s -S

clean:
	rm -rf $(BUILD_DIR)

bear:
	$(MAKE) clean
	bear -- $(MAKE) $(OBJ)

-include $(DEP)

.PHONY: all run debug clean
