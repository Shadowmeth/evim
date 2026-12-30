CC        := gcc
TARGET    := evim
BUILD_DIR := build

SANITIZE  := -fsanitize=address -fno-omit-frame-pointer
CPPFLAGS  := -Iinclude -Isrc -MMD -MP
CFLAGS    := -std=gnu11 -Wall -Wextra -g -O0 $(SANITIZE)
LDFLAGS   := $(SANITIZE)
LDLIBS    :=

SRCS := main.c $(wildcard src/*.c) $(wildcard include/*.c)
OBJS := $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean

all: $(BUILD_DIR)/$(TARGET)

# Link all object files into the executable
$(BUILD_DIR)/$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# Compile each .c file into build/, keeping the same folder layout
$(BUILD_DIR)/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: all
	./$(BUILD_DIR)/$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

# Rebuild .c files when a header they include changes
-include $(DEPS)
