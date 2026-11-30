# Generic NEORV32 application makefile for the RAT benchmarks (used by rat_build.sh).
#   make -C <bench dir> -f <tools>/app.mk NEORV32_HOME=... APP_SRC=... APP_OBJ=... clean_all image
MARCH  ?= rv32im_zicsr_zifencei
EFFORT ?= -Os
IMEM_KB ?= 32
DMEM_KB ?= 8
RAT_TOOLS := $(dir $(lastword $(MAKEFILE_LIST)))
override USER_FLAGS += -Wl,--defsym,__neorv32_rom_size=$(IMEM_KB)k
# RAM_RESERVE bytes at the bottom of DMEM are left out of the program's RAM (the fault
# injector keeps its campaign state there, below every array a faulty kernel could sweep)
RAM_RESERVE ?= 0
override USER_FLAGS += -Wl,--defsym,__neorv32_ram_base=$(shell printf 0x%x $$((0x80000000 + $(RAM_RESERVE))))
override USER_FLAGS += -Wl,--defsym,__neorv32_ram_size=$(shell echo $$(($(DMEM_KB) * 1024 - $(RAM_RESERVE))))
APP_INC ?= -I . -I $(RAT_TOOLS)
include $(NEORV32_HOME)/sw/common/common.mk
