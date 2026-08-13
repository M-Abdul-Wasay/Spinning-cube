ASCII 3D Spinning Cube Renderer in C++
A lightweight, zero-dependency 3D graphics renderer written entirely in raw C++ that renders a spinning 3D cube directly inside the Linux terminal using character-based pixel buffers and transformation matrices.

Features
Bypasses modern graphics APIs and heavy game engines to handle projection and rasterization purely via CPU math.

Implements 3D Euler angle rotation mathematics to handle real-time rotational movement across X, Y, and Z axes.

Maps 3D coordinates onto a 2D ASCII grid, utilizing character density shading to give the cube a solid, shaded appearance as it rotates.

Features an optimized execution loop with a targeted frame-delay to maintain fluid motion inside standard terminal emulators.

Tech Stack and Environment
Language: C++

OS: Linux

Compiler: g++

How to Build and Run
Save the source file as cube.cpp, open your terminal, and run the following commands:

Bash
g++ cube.cpp -o cube
./cube
