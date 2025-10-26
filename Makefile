# Makefile - Simple Build Script for Adventure Game
#
# This is an alternative to CMake for quick compilation
# Usage:
#   make        - Build the game
#   make run    - Build and run the game
#   make clean  - Remove build files

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

# Directories
SRC_DIR = src
BUILD_DIR = build
INCLUDE_DIR = include

# Source files
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/Player.cpp $(SRC_DIR)/Collision.cpp $(SRC_DIR)/TileMap.cpp $(SRC_DIR)/Camera.cpp $(SRC_DIR)/NPC.cpp $(SRC_DIR)/DialogueUI.cpp

# Object files (in build directory)
OBJECTS = $(BUILD_DIR)/main.o $(BUILD_DIR)/Player.o $(BUILD_DIR)/Collision.o $(BUILD_DIR)/TileMap.o $(BUILD_DIR)/Camera.o $(BUILD_DIR)/NPC.o $(BUILD_DIR)/DialogueUI.o

# Output executable
TARGET = $(BUILD_DIR)/AdventureGame

# Default target - build the game
all: $(TARGET)
	@echo "Build complete! Run with: ./$(TARGET)"

# Link object files to create executable
$(TARGET): $(OBJECTS)
	@echo "Linking..."
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Build and run
run: $(TARGET)
	@echo "Running game..."
	./$(TARGET)

# Clean build files
clean:
	@echo "Cleaning build files..."
	rm -rf $(BUILD_DIR)/*.o $(TARGET)
	@echo "Clean complete!"

# Phony targets (not actual files)
.PHONY: all run clean
