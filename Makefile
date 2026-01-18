# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Iincludes
LDFLAGS = -lncurses -lm

# Directories
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = .

# Target executable
TARGET = $(BIN_DIR)/cheatbox

# Source files
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/display.c \
       $(SRC_DIR)/data.c \
       $(SRC_DIR)/cJSON.c

# Object files
OBJS = $(OBJ_DIR)/main.o \
       $(OBJ_DIR)/display.o \
       $(OBJ_DIR)/data.o \
       $(OBJ_DIR)/cJSON.o

# Default target
all: $(TARGET)

# Create obj directory if it doesn't exist
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Rebuild from scratch
rebuild: clean all

# Run the program
run: $(TARGET)
	./$(TARGET)

# Phony targets
.PHONY: all clean rebuild run