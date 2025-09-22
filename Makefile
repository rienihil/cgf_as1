# Compiler
CXX = g++
CXXFLAGS = -Wall -std=c++17

# Libraries for OpenGL and GLFW
LIBS = -lglfw -ldl -lm

# Source files
GLAD = glad.c
SRC_SHAPES = shapes.cpp
SRC_SCENE = scene.cpp
SRC_TRIANGLE = red_triangle.cpp
SRC_SQUARE = blue_square.cpp

# Output binaries
BIN_SHAPES = shapes
BIN_SCENE = scene
BIN_TRIANGLE = red_triangle
BIN_SQUARE = blue_square

# Default target - build all
all: $(BIN_SHAPES) $(BIN_SCENE) $(BIN_TRIANGLE) $(BIN_SQUARE)

# Build Red Triangle
$(BIN_TRIANGLE): $(SRC_TRIANGLE) $(GLAD)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

# Build Blue Square
$(BIN_SQUARE): $(SRC_SQUARE) $(GLAD)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

# Build Part 1 - Shapes
$(BIN_SHAPES): $(SRC_SHAPES) $(GLAD)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

# Build Part 2 - Scene
$(BIN_SCENE): $(SRC_SCENE) $(GLAD)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

# Run targets
run_shapes: $(BIN_SHAPES)
	./$(BIN_SHAPES)

run_scene: $(BIN_SCENE)
	./$(BIN_SCENE)

run_triangle: $(BIN_TRIANGLE)
	./$(BIN_TRIANGLE)

run_square: $(BIN_SQUARE)
	./$(BIN_SQUARE)

# Clean build files
clean:
	rm -f $(BIN_SHAPES) $(BIN_SCENE) $(BIN_TRIANGLE) $(BIN_SQUARE)

.PHONY: all clean run_shapes run_scene run_triangle run_square
