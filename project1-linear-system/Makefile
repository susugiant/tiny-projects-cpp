CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -g
LDFLAGS = -lm

# Directories
SRC_DIR = src
INCLUDE_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# Source files
SOURCES = $(SRC_DIR)/Vector.cpp $(SRC_DIR)/Matrix.cpp $(SRC_DIR)/LinearSystem.cpp $(SRC_DIR)/PosSymLinSystem.cpp $(SRC_DIR)/LinearRegression.cpp main.cpp
OBJECTS = $(OBJ_DIR)/Vector.o $(OBJ_DIR)/Matrix.o $(OBJ_DIR)/LinearSystem.o $(OBJ_DIR)/PosSymLinSystem.o $(OBJ_DIR)/LinearRegression.o $(OBJ_DIR)/main.o

# Executable
TARGET = $(BIN_DIR)/linear_system_solver

# Phony targets
.PHONY: all clean run

# Default target
all: $(TARGET)

# Create directories if they don't exist
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Link executable
$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -o $@ $^ $(LDFLAGS)
	@echo "Build successful! Run with: ./$(TARGET)"

# Compile source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Run executable
run: $(TARGET)
	./$(TARGET)

# Clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Clean complete"

# Debug information
debug: CXXFLAGS += -DDEBUG
debug: all
	@echo "Debug build complete"
