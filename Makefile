#
# File: Makefile
# Author: ylyamin
#
# make         build build/app.exe (only what changed, headers included)
# make run     build and start it
# make clean   remove build/
# make v=1     show the full commands
#

TARGET_NAME = app
BUILD_DIR  ?= build
SRC_DIR     = src
TARGET      = $(BUILD_DIR)/$(TARGET_NAME).exe

SRC  = $(SRC_DIR)/sdl_backend.c
SRC += $(SRC_DIR)/render.c
SRC += $(SRC_DIR)/math3d.c
SRC += $(SRC_DIR)/model_loader.c

OBJS = $(SRC:%=$(BUILD_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

CC       = gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -O2 -g
CPPFLAGS = -I$(SRC_DIR) -MMD -MP
LDLIBS   = -lSDL3

ifeq ($(v), 1)
CMD_PREFIX =
else
CMD_PREFIX = @
endif

.DEFAULT_GOAL := all

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo LD $@
	$(CMD_PREFIX)$(CC) -o $@ $(OBJS) $(LDLIBS)

$(BUILD_DIR)/%.c.o: %.c
	@echo CC $<
	$(CMD_PREFIX)mkdir -p $(dir $@)
	$(CMD_PREFIX)$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: all
	start $(TARGET)

clean:
	@echo REMOVE $(BUILD_DIR)/
	$(CMD_PREFIX)rm -rf $(BUILD_DIR)

-include $(DEPS)

.PHONY: all run clean
