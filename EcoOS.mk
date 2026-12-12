ifeq ($(OS),Windows_NT)
    SHELL := cmd.exe
    .SHELLFLAGS := /d /c
    PLATFORM = windows-x86_64
    EXE = .exe
    win_path = $(subst /,\,$(1))
    make_dir = if not exist "$(call win_path,$(1))" mkdir "$(call win_path,$(1))"
    remove_file = if exist "$(call win_path,$(1))" del /q /f "$(call win_path,$(1))"
    remove_dir = if exist "$(call win_path,$(1))" rmdir /q /s "$(call win_path,$(1))"
    replace_file = move /y "$(call win_path,$(1))" "$(call win_path,$(2))" >nul
    define write_config
	@echo "$(subst ",',$(1))" > "$(call win_path,$@.tmp)"
	@fc /b "$(call win_path,$@.tmp)" "$(call win_path,$@)" >nul 2>nul && del /q "$(call win_path,$@.tmp)" || $(call replace_file,$@.tmp,$@)
    endef
else
    ECO_TOOLCHAIN ?= $(HOME)/Dev/Tools
    ECO_FRAMEWORK ?= $(HOME)/Dev/Eco.Framework-20261201
    ifeq ($(shell uname -s),Darwin)
        PLATFORM = macos-$(shell uname -m)
    else
        PLATFORM = linux-x86_64
    endif
    make_dir = mkdir -p "$(1)"
    remove_file = rm -f "$(1)"
    remove_dir = rm -rf "$(1)"
    replace_file = mv -f "$(1)" "$(2)"
    shell_quote = '$(subst ','"'"',$(1))'
    define write_config
	@printf '%s\n' $(call shell_quote,$(1)) > "$@.tmp"
	@if cmp -s "$@.tmp" "$@"; then $(call remove_file,$@.tmp); else $(call replace_file,$@.tmp,$@); fi
    endef
endif

TOOLCHAIN = $(ECO_TOOLCHAIN)/eco-aarch64-none-elf-gcc-13.2.0-$(PLATFORM)/bin
TOOL = $(TOOLCHAIN)/aarch64-none-elf-
CC = $(TOOL)gcc$(EXE)
AR = $(TOOL)gcc-ar$(EXE)
OBJCOPY = $(TOOL)objcopy$(EXE)
OBJDUMP = $(TOOL)objdump$(EXE)
NM = $(TOOL)nm$(EXE)

# В зависимостях Make пробел экранируется, в командах путь берётся в кавычки.
empty :=
space := $(empty) $(empty)
make_path = $(subst $(space),\$(space),$(1))

.DELETE_ON_ERROR:
