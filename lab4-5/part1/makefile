CC      := gcc
ASM     := nasm
ASFLAGS := -f elf64 -g -F dwarf
LDFLAGS := -g -no-pie
BIN     := bin
TARGET  := $(BIN)/task1

.PHONY: all run clean distclean

all: $(TARGET)

$(TARGET): $(BIN)/task1.o
	$(CC) $(LDFLAGS) $^ -o $@

$(BIN)/%.o: %.asm | $(BIN)
	$(ASM) $(ASFLAGS) $< -o $@

$(BIN):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(BIN)/*.o

distclean:
	rm -rf $(BIN)
