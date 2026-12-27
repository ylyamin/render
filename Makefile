#
# File: Makefile
# Author: ylyamin
#
# make                    Windows app: build/sdl/app.exe (SDL3)
# make run                build and start it
# make PLATFORM=riscv     renderer core for RISC-V (bare metal, e.g. Allwinner D1):
#                         build/riscv/librender.a, checks that the core is portable
# make clean              remove build/
# make v=1                show the full commands
#
# The core file list is in core.mk, also used by allwinner_d1_hal.
#

PLATFORM  ?= sdl
BUILD_DIR ?= build/$(PLATFORM)
SRC_DIR    = src

RENDER_DIR = .
include core.mk

SRC  = $(RENDER_CORE_SRC)
INC  = $(RENDER_CORE_INC)

ifeq ($(PLATFORM), sdl)
CC       = gcc
SRC     += $(SRC_DIR)/port/sdl/main_sdl.c
LDLIBS   = -lSDL3
TARGET   = $(BUILD_DIR)/app.exe
else ifeq ($(PLATFORM), riscv)
CROSS_COMPILE ?= riscv-none-elf-
CC       = $(CROSS_COMPILE)gcc
AR       = $(CROSS_COMPILE)ar
ARCH     = -march=rv64imafd_zicsr -mabi=lp64d -mcmodel=medany -ffreestanding
TARGET   = $(BUILD_DIR)/librender.a
else
$(error PLATFORM must be sdl or riscv)
endif

OBJS = $(SRC:%=$(BUILD_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

CFLAGS  ?= -std=c11 -Wall -Wextra -O2 -g
CPPFLAGS = $(addprefix -I,$(INC)) -MMD -MP
ALL_CFLAGS = $(ARCH) $(CFLAGS) $(RENDER_CORE_CFLAGS)

ifeq ($(v), 1)
CMD_PREFIX =
else
CMD_PREFIX = @
endif

.DEFAULT_GOAL := all

all: $(TARGET)

$(BUILD_DIR)/app.exe: $(OBJS)
	@echo LD $@
	$(CMD_PREFIX)$(CC) -o $@ $(OBJS) $(LDLIBS)

$(BUILD_DIR)/librender.a: $(OBJS)
	@echo AR $@
	$(CMD_PREFIX)rm -f $@
	$(CMD_PREFIX)$(AR) rcs $@ $(OBJS)

$(BUILD_DIR)/%.c.o: %.c
	@echo CC $<
	$(CMD_PREFIX)mkdir -p $(dir $@)
	$(CMD_PREFIX)$(CC) $(CPPFLAGS) $(ALL_CFLAGS) -c $< -o $@

run: all
	start $(TARGET)

clean:
	@echo REMOVE build/
	$(CMD_PREFIX)rm -rf build

-include $(DEPS)

.PHONY: all run clean
