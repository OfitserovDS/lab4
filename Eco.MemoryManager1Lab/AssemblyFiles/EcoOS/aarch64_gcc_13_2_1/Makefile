.DEFAULT_GOAL := all
BUILD_RULES := ../../../../EcoOS.mk
include $(BUILD_RULES)

TARGET ?= 1
DEBUG ?= 0

ifeq ($(DEBUG),1)
    MODE = Debug
    DEBUG_FLAGS = -g
else
    MODE = Release
endif
ifeq ($(TARGET),1)
    CONFIG = Static$(MODE)
    COMPONENT_FLAGS = -DECO_LIB
    FILE = lib81589BFED0B84B1194524BEE623E1838.a
else
    CONFIG = Dynamic$(MODE)
    COMPONENT_FLAGS = -fPIC -DECO_DLL
    FILE = 81589BFED0B84B1194524BEE623E1838.so
    LDFLAGS = -shared -nostdlib -Wl,--no-undefined
endif

OUT_DIR = ../../../BuildFiles/EcoOS/arm64-v8a/$(CONFIG)
OBJ_DIR = .build/$(CONFIG)
OUTPUT = $(OUT_DIR)/$(FILE)
SETTINGS = $(OBJ_DIR)/config
SOURCES := $(wildcard ../../../SourceFiles/*.c)
OBJECTS = $(patsubst ../../../SourceFiles/%.c,$(OBJ_DIR)/%.o,$(SOURCES))
SDK_COMPONENTS = Eco.Core1 Eco.InterfaceBus1 Eco.MemoryManager1
INCLUDES = -I../../../HeaderFiles -I../../../SharedFiles \
    $(foreach component,$(SDK_COMPONENTS),-isystem "$(ECO_FRAMEWORK)/$(component)/SharedFiles")
CCFLAGS = $(COMPONENT_FLAGS) $(DEBUG_FLAGS) -std=c90 -Wall -Wextra -Wno-missing-braces \
    -ffreestanding -fno-stack-protector -march=armv8-a+simd -mtune=cortex-a53 -mstrict-align \
    -fno-tree-loop-vectorize -fno-tree-slp-vectorize -fno-builtin -mno-outline-atomics \
    -DECO_OS -DECO_AARCH64 -DUGUID_UTILITY

.PHONY: all clean FORCE
all: $(OUTPUT)

$(OBJ_DIR) $(OUT_DIR):
	@$(call make_dir,$@)

$(SETTINGS): FORCE | $(OBJ_DIR)
	$(call write_config,$(CC) $(AR) $(CPPFLAGS) $(CCFLAGS) $(INCLUDES) $(LDFLAGS) $(SOURCES))

$(OBJ_DIR)/%.o: ../../../SourceFiles/%.c Makefile $(BUILD_RULES) $(SETTINGS) $(call make_path,$(CC)) | $(OBJ_DIR)
	"$(CC)" $(CPPFLAGS) $(CCFLAGS) $(INCLUDES) -MD -MP -MF "$(@:.o=.d)" -MQ "$@" -c "$<" -o "$@"

ifeq ($(TARGET),1)
$(OUTPUT): $(OBJECTS) $(SETTINGS) $(call make_path,$(AR)) | $(OUT_DIR)
	@$(call remove_file,$@.tmp)
	"$(AR)" rcs "$@.tmp" $(OBJECTS)
	@$(call replace_file,$@.tmp,$@)
else
$(OUTPUT): $(OBJECTS) $(SETTINGS) $(call make_path,$(CC)) | $(OUT_DIR)
	"$(CC)" $(LDFLAGS) -o "$@" $(OBJECTS)
endif

clean:
	@$(call remove_dir,$(OBJ_DIR))
	@$(call remove_file,$(OUTPUT))
	@$(call remove_file,$(OUTPUT).tmp)

FORCE:

-include $(OBJECTS:.o=.d)
