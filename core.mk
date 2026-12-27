#
# File: core.mk
# Author: ylyamin
#
# Platform independent renderer sources, for any build system:
#   RENDER_DIR = path/to/render
#   include $(RENDER_DIR)/core.mk
#   SRC    += $(RENDER_CORE_SRC)
#   INC    += $(RENDER_CORE_INC)
#   CFLAGS += $(RENDER_CORE_CFLAGS)   (for these files)
#
# Needs from the C library only malloc, realloc, free, memcpy, memset.
#

RENDER_DIR ?= .

RENDER_CORE_SRC  = $(RENDER_DIR)/src/core/math3d.c
RENDER_CORE_SRC += $(RENDER_DIR)/src/core/model_loader.c
RENDER_CORE_SRC += $(RENDER_DIR)/src/core/raster.c
RENDER_CORE_SRC += $(RENDER_DIR)/src/core/render.c

RENDER_CORE_INC  = $(RENDER_DIR)/src/core

# sqrt as one FPU instruction, no libm call
RENDER_CORE_CFLAGS = -fno-math-errno
