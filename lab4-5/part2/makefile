CC      := gcc
ASM     := nasm
CFLAGS  := -g -Wall -Wextra
ASFLAGS := -f elf64 -g -F dwarf
LDFLAGS := -g -no-pie
BIN     := bin
TARGET  := $(BIN)/lab2

C_SRCS   := $(wildcard *.c)
ASM_SRCS := $(wildcard *.asm)
OBJS     := $(patsubst %.c,$(BIN)/%.o,$(C_SRCS)) $(patsubst %.asm,$(BIN)/%.o,$(ASM_SRCS))

.PHONY: all run clean distclean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@

$(BIN)/%.o: %.c | $(BIN)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BIN)/%.o: %.asm | $(BIN)
	$(ASM) $(ASFLAGS) $< -o $@

$(BIN):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(BIN)/*.o $(BIN)/*.d

distclean:
	rm -rf $(BIN)

-include $(wildcard $(BIN)/*.d)
