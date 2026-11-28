ROOT ?= ../..
BUILD_DIR := build

ifeq ($(OS),Windows_NT)
    CC ?= clang
    LD ?= ld.lld
else
    CC ?= clang
    LD ?= ld.lld
endif

TARGET := $(BUILD_DIR)/mod.elf
LDSCRIPT := mod.ld
CFLAGS := -target mips -mips2 -mabi=32 -O2 -G0 -mno-abicalls -mno-odd-spreg -mno-check-zero-division \
    -fomit-frame-pointer -ffast-math -fno-unsafe-math-optimizations -fno-builtin-memset \
    -Wall -Wextra -Wno-incompatible-library-redeclaration -Wno-unused-parameter -Wno-unknown-pragmas \
    -Wno-unused-variable -Wno-missing-braces -Wno-unsupported-floating-point-opt -Werror=section
CPPFLAGS := -nostdinc -D_LANGUAGE_C -DMIPS -DGBI_DOWHILE -DF3DEX_GBI -DF3D_OLD -DTARGET_N64 \
    -I include -I $(ROOT)/lib/mk64/include -I $(ROOT)/lib/mk64/src \
    -I $(ROOT)/lib/mk64/src/racing -I $(ROOT)/lib/mk64/include/libc
LDFLAGS := -nostdlib -T $(LDSCRIPT) -Map $(BUILD_DIR)/mod.map --unresolved-symbols=ignore-all --emit-relocs -e 0 --no-nmagic

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/mod.o: src/mod.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(TARGET): $(BUILD_DIR)/mod.o $(LDSCRIPT)
	$(LD) $(BUILD_DIR)/mod.o $(LDFLAGS) -o $@

all: $(TARGET)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
