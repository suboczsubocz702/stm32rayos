
.DEFAULT_GOAL := all

TARGET    := stm32rayos
BUILD     := build
LINKER    := linker/stm32h755.ld

# Toolchain
PREFIX    := arm-none-eabi-
CC        := $(PREFIX)gcc
OBJCOPY   := $(PREFIX)objcopy
OBJDUMP   := $(PREFIX)objdump
SIZE      := $(PREFIX)size
GDB       := $(PREFIX)gdb
OPENOCD   := openocd
OCD_CFG   := openocd.cfg

# CPU architecture
CPU       := -mcpu=cortex-m7 -mthumb -mfloat-abi=soft

# Compiler flags
CPPFLAGS  := -Iinclude

CFLAGS    := $(CPU) \
             -std=c17 \
             -ffreestanding \
             -fno-builtin \
             -ffunction-sections \
             -fdata-sections \
             -Wall \
             -Wextra \
             -Og \
             -g3

# Assembler flags
ASFLAGS   := $(CPU) -g3

# Header dependencies
DEPFLAGS  := -MMD -MP

# Linker flags
LDFLAGS   := $(CPU) \
             -nostdlib \
             -T $(LINKER) \
             -Wl,--gc-sections,--build-id=none,-Map=$(BUILD)/$(TARGET).map

# Source files
C_SRC     := kernel/main.c \
			 drviers/rcc.c \
			 drivers/gpio.c
ASM_SRC   := arch/startup.s

# Object files
OBJ       := $(addprefix $(BUILD)/,$(C_SRC:.c=.o) $(ASM_SRC:.s=.o))
DEP       := $(addprefix $(BUILD)/,$(C_SRC:.c=.d))

ELF       := $(BUILD)/$(TARGET).elf
BIN       := $(BUILD)/$(TARGET).bin

.PHONY: all clean flash probe debug gdb size disasm

# Default target
all: $(ELF) $(BIN)

# Compile C source files
$(BUILD)/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

# Assemble startup files
$(BUILD)/%.o: %.s Makefile
	@mkdir -p $(@D)
	$(CC) $(ASFLAGS) -c $< -o $@

# Link object files
$(ELF): $(OBJ) $(LINKER) Makefile
	$(CC) $(LDFLAGS) $(OBJ) -o $@
	$(SIZE) $@

# Generate binary image
$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

# Test hardware connection
probe:
	$(OPENOCD) -f $(OCD_CFG) -c "init; targets; shutdown"

# Flash firmware
flash: $(ELF)
	$(OPENOCD) -f $(OCD_CFG) -c "program $(ELF) verify reset exit"

# Start OpenOCD server
debug:
	$(OPENOCD) -f $(OCD_CFG)

# Start GDB
gdb: $(ELF)
	$(GDB) $(ELF) -ex "target extended-remote localhost:3333" -ex "monitor reset halt"

# Display memory usage
size: $(ELF)
	$(SIZE) -A $(ELF)

# Generate disassembly
disasm: $(ELF)
	$(OBJDUMP) -d -S $(ELF) > $(BUILD)/$(TARGET).lst

# Remove build artifacts
clean:
	rm -rf $(BUILD)

# Include header dependencies
-include $(DEP)
