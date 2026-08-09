# rubix

A Rubik's Cube simulation engine in C++. `cube.h` tracks a full 6-face cube state and implements clockwise/counter-clockwise rotation logic for all 6 faces (U, D, F, B, L, R) via sticker-rotation on the affected edges, plus a terminal display (with optional ANSI color) and a solved-state check.

`main.cpp` is the intended home for a `CubeSolver` base class and derived solving strategies built on top of the cube engine, using runtime polymorphism. That part is a work in progress: the simulation engine is complete and functional, the solver logic itself isn't implemented yet.
