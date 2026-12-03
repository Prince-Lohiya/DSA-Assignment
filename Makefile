CC        ?= gcc
CPPFLAGS  ?= -Iinclude
CFLAGS    ?= -Wall -Wextra -Wpedantic -O2

SRC_DIR   := src
BUILD_DIR := build
SRC       := $(SRC_DIR)/main.c $(SRC_DIR)/heap.c $(SRC_DIR)/ui.c $(SRC_DIR)/randgen.c
OBJ       := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC))
DEP       := $(OBJ:.o=.d)

ifeq ($(OS),Windows_NT)
    EXE := .exe
endif
TARGET    := triage$(EXE)

ifeq ($(OS),Windows_NT)
    ifeq ($(wildcard $(SHELL)),)
        MKDIR_BUILD = if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
        CLEAN_CMD   = (if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)) & (if exist $(TARGET) del /q $(TARGET))
    else
        MKDIR_BUILD = mkdir -p $(BUILD_DIR)
        CLEAN_CMD   = rm -rf $(BUILD_DIR) $(TARGET)
    endif
else
    MKDIR_BUILD = mkdir -p $(BUILD_DIR)
    CLEAN_CMD   = rm -rf $(BUILD_DIR) $(TARGET)
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR):
	$(MKDIR_BUILD)

# -MMD -MP: auto-track header dependencies so editing a .h rebuilds what uses it
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(CLEAN_CMD)

-include $(DEP)
