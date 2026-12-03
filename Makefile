CC      ?= gcc
CFLAGS  ?= -Wall -Wextra -Wpedantic -O2
SRC     := main.c heap.c ui.c randgen.c
OBJ     := $(SRC:.c=.o)
DEP     := $(OBJ:.o=.d)

ifeq ($(OS),Windows_NT)
    EXE := .exe
endif
TARGET  := triage$(EXE)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

# -MMD -MP: auto-track header dependencies so editing a .h rebuilds what uses it
%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM) $(OBJ) $(DEP) $(TARGET)

-include $(DEP)