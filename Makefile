CC ?= gcc
CFLAGS += -Wall -Wextra -std=c89 -pedantic -I.

CFILES := src/main.c
BUILD_DIR := build

OBJS := $(CFILES:%.c=$(BUILD_DIR)/%.o)
TARGET := $(BUILD_DIR)/getopt

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CC) -o $@ $^

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ -c $<

clean:
	rm -rf $(BUILD_DIR)
