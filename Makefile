#
# File: Makefile
# Author: ylyamin
#

# Variables
TARGET_NAME = app
TARGET_EXT = exe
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
SRC +=	$(SRC_DIR)/sdl_backend.c
SRC +=	$(SRC_DIR)/render.c
SRC +=	$(SRC_DIR)/algebra.c
SRC +=	$(SRC_DIR)/model_loader.c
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

CFLAGS =
LFLAGS = -lregex -lSDL3

# Sources
OBJS = $(SRC:%=$(BUILD_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

# Includes
INC_FLAGS = $(addprefix -I,$(INC))

# Targets
$(BUILD_DIR)/%.c.o: %.c
	@echo CC $<
	$(CMD_PREFIX)mkdir -p $(dir $@)
	$(CMD_PREFIX)$(CC) $(INC_FLAGS) $(CFLAGS) -c $< -o $@ 

build: $(BUILD_DIR)/$(TARGET_NAME).$(TARGET_EXT)

$(BUILD_DIR)/$(TARGET_NAME).$(TARGET_EXT): $(OBJS)
	@echo LD $(BUILD_DIR)/$(TARGET_NAME).$(TARGET_EXT)
	$(CMD_PREFIX)${LD} -o $(BUILD_DIR)/$(TARGET_NAME).$(TARGET_EXT) $(OBJS) ${LFLAGS} 
#cp $(SRC_DIR)/SDL3.dll $(BUILD_DIR)

run: 
	start $(BUILD_DIR)/$(TARGET_NAME).$(TARGET_EXT)

clean:
	@echo REMOVE $(BUILD_DIR)/
	$(CMD_PREFIX)rm -rf $(BUILD_DIR)/$(TARGET_NAME).$(TARGET_EXT)

all: clean build #run

-include $(DEPS)
.PHONY: all clean