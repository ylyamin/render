#
# File: Makefile
# Author: ylyamin
#

# Variables
TARGET_NAME = app
BUILD_DIR = build
SRC_DIR = src
.DEFAULT_GOAL := all

# Check if verbosity is ON (v=1) for build process
CMD_PREFIX_DEFAULT := @
ifeq ($(v), 1)
	CMD_PREFIX :=
else
	CMD_PREFIX := $(CMD_PREFIX_DEFAULT)
endif

# Sources
SRC +=	$(SRC_DIR)/hello.c
INC +=	$(SRC_DIR)

#include $(SRC_DIR)/components/Makefile

#Toolcahin
AS = gcc
CC = gcc
LD = gcc
GDB = gdb
OBJCOPY = objcopy
OBDUMP = objdump
SIZE = size

CFLAGS = -lSDL3
LFLAGS = -lSDL3

# Sources
OBJS = $(SRC:%=$(BUILD_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

# Includes
INC_FLAGS = $(addprefix -I,$(INC))

# Targets
#$(BUILD_DIR)/%.c.o: %.c
#	@echo CC $<
#	$(CMD_PREFIX)mkdir -p $(dir $@)
#	$(CMD_PREFIX)$(CC) $(INC_FLAGS) $(CFLAGS) -c $< -o $@ 

$(BUILD_DIR)/$(TARGET_NAME).exe: #$(OBJS)
	@echo LD $(BUILD_DIR)/$(TARGET_NAME).exe
	$(CMD_PREFIX)${LD} $(SRC) -o $(BUILD_DIR)/$(TARGET_NAME).exe ${LFLAGS}
#cp $(SRC_DIR)/SDL3.dll $(BUILD_DIR)

all: clean $(BUILD_DIR)/$(TARGET_NAME).exe run

run: 
	./$(BUILD_DIR)/$(TARGET_NAME).exe

clean:
	@echo REMOVE $(BUILD_DIR)/
	$(CMD_PREFIX)rm -rf $(BUILD_DIR)/*

-include $(DEPS)
.PHONY: all clean