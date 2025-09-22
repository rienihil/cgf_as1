# OpenGL Shapes and Scene Project

This project demonstrates modern OpenGL using GLFW and GLAD to draw geometric shapes and create a 2D scene.  
It is divided into several parts:

## Project Structure

??? Makefile
??? README.md
??? glad.c
??? blue_square.cpp
??? red_triangle.cpp
??? shapes.cpp
??? scene.cpp

## Task 1

Red Triangle (red_triangle.cpp): A simple program that draws a red triangle.

Run with:
make run_triangle

Blue Square (blue_square.cpp): A simple program that draws a solid blue square.

Run with:
make run_square

## Task 2

### Part 1: Shapes (shapes.cpp)
- Circle (with gradient red coloring)
- Ellipse (flat, solid red)
- RGB triangle (red, green, blue vertices)
- Stack of black and white squares

Run with:
make run_shapes

### Part 2: Creative Scene (scene.cpp)

A full scene with:
- Gradient background sky
- Glowing sun
- Procedural jagged mountains
- Calm reflective lake

Run with:
make run_scene

## Requirements

To run this project, you need:
- g++ compiler
- GLFW
- GLAD
- OpenGL 3.3 Core Profile or later

## Build Instructions

Build All Programs:
make

Build Individual Programs
make shapes
make scene
make red_triangle
make blue_square

Clean Compiled Files
make clean