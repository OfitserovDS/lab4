.DEFAULT_GOAL := all
BUILD_RULES := ../../../../EcoOS.mk
include $(BUILD_RULES)

DEBUG ?= 0
ifeq ($(DEBUG),1)
    MODE = Debug
    OUT_DIR = debug
    DEBUG_FLAGS = -g
else
    MODE = Release
    OUT_DIR = .
endif

LAB = ../../../../Eco.MemoryManager1Lab
LAB_CONFIG = AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
LAB_LIB = $(LAB)/BuildFiles/EcoOS/arm64-v8a/Static$(MODE)/lib81589BFED0B84B1194524BEE623E1838.a
SDK_BUILD = BuildFiles/EcoOS/arm64-v8a/StaticRelease
SDK_LIBS = Eco.InterfaceBus1/$(SDK_BUILD)/lib00000000000000000000000042757331.a \
    Eco.MemoryManager1/$(SDK_BUILD)/lib0000000000000000000000004D656D31.a \
    Eco.IPCC.Mailbox1/$(SDK_BUILD)/libF10BC39A4F2143CF8A1E104650A2C302.a \
    Eco.VFB1/$(SDK_BUILD)/lib939B1DCDB6404F7D9C072291AF252188.a
LIB_DEPS = $(foreach lib,$(SDK_LIBS),$(call make_path,$(ECO_FRAMEWORK)/$(lib)))
LIBS = "$(LAB_LIB)" $(foreach lib,$(SDK_LIBS),"$(ECO_FRAMEWORK)/$(lib)")
SDK_COMPONENTS = Eco.Core1 Eco.InterfaceBus1 Eco.MemoryManager1 Eco.IPCC.Mailbox1 Eco.VFB1
INCLUDES = -I$(LAB)/SharedFiles \
    $(foreach component,$(SDK_COMPONENTS),-isystem "$(ECO_FRAMEWORK)/$(component)/SharedFiles")

OBJ_DIR = .build/$(MODE)
SETTINGS = $(OBJ_DIR)/config
ELF = $(OUT_DIR)/kernel.elf
IMAGE = $(OUT_DIR)/kernel8.img
LIST = $(OUT_DIR)/kernel.list
MAP = $(OUT_DIR)/kernel.map
OBJECTS = $(addprefix $(OBJ_DIR)/,MySimpleEcoOS.o EcoMemoryUnitTest.o entry.o)
vpath %.c ../../../SourceFiles ../../../UnitTestFiles/SourceFiles
vpath %.S ../../../SourceFiles
CFLAGS = -std=c90 -Wall -Wextra -Wno-missing-braces $(DEBUG_FLAGS) \
    -march=armv8-a+simd -mtune=cortex-a53 -mno-outline-atomics \
    -ffreestanding -fno-builtin -fno-stack-protector \
    -fno-tree-loop-vectorize -fno-tree-slp-vectorize \
    -DECO_LIB -DECO_OS -DECO_AARCH64 -DECO_BCM283X -DUGUID_UTILITY
LDFLAGS = -static -nostdlib -nostartfiles -Wl,-T,startup.ld

.PHONY: all Pi3-64 clean FORCE
all: Pi3-64
Pi3-64: $(IMAGE) $(LIST) $(MAP)

$(OBJ_DIR) $(OUT_DIR):
	@$(call make_dir,$@)

$(SETTINGS): FORCE | $(OBJ_DIR)
	$(call write_config,$(CC) $(CPPFLAGS) $(CFLAGS) $(ASFLAGS) $(INCLUDES) $(LDFLAGS) $(LIBS))

$(OBJ_DIR)/%.o: %.c Makefile $(BUILD_RULES) $(SETTINGS) $(call make_path,$(CC)) | $(OBJ_DIR)
	"$(CC)" $(CPPFLAGS) $(CFLAGS) $(INCLUDES) -MD -MP -MF "$(@:.o=.d)" -MQ "$@" -c "$<" -o "$@"

$(OBJ_DIR)/%.o: %.S Makefile $(BUILD_RULES) $(SETTINGS) $(call make_path,$(CC)) | $(OBJ_DIR)
	"$(CC)" $(CPPFLAGS) $(CFLAGS) $(ASFLAGS) $(INCLUDES) -MD -MP -MF "$(@:.o=.d)" -MQ "$@" -c "$<" -o "$@"

$(ELF): $(OBJECTS) startup.ld $(LAB_LIB) $(LIB_DEPS) $(call make_path,$(CC)) | $(OUT_DIR)
	"$(CC)" $(CFLAGS) $(LDFLAGS) -o "$@" $(OBJECTS) -Wl,--start-group $(LIBS) -Wl,--end-group

$(IMAGE): $(ELF) $(call make_path,$(OBJCOPY))
	"$(OBJCOPY)" -O binary "$<" "$@"

$(LIST): $(ELF) $(call make_path,$(OBJDUMP))
	"$(OBJDUMP)" -g "$<" > "$@"

$(MAP): $(ELF) $(call make_path,$(NM))
	"$(NM)" -n "$<" > "$@"

$(LAB_LIB): FORCE
	$(MAKE) -C "$(LAB)/$(LAB_CONFIG)" TARGET=1 DEBUG=$(DEBUG)

clean:
	@$(call remove_dir,$(OBJ_DIR))
	@$(call remove_file,$(ELF))
	@$(call remove_file,$(IMAGE))
	@$(call remove_file,$(LIST))
	@$(call remove_file,$(MAP))
	$(MAKE) -C "$(LAB)/$(LAB_CONFIG)" TARGET=1 DEBUG=$(DEBUG) clean

FORCE:

-include $(OBJECTS:.o=.d)
