# C++ Stack-Based Maze Solver

A console-based maze-solving application developed in C++ as a 3-person team project for the Data Structures course. The program reads maze layouts from text files and finds the exit path using a custom linked-list stack and a backtracking algorithm.

## Key Features

- **Custom Template Stack (`Stack.hpp`):** Linked-list based generic stack implementation (`push`, `pop`, `topAndPop`, `isEmpty`) without relying on STL containers.
- **Backtracking Pathfinding (`Labirent.cpp`):** Navigates the maze step-by-step using `Konum` coordinates and directional states (`ASAGI`, `SOL`, `YUKARI`, `SAG`), backtracking automatically when hitting dead ends.
- **File-Based Map Loading:** Reads custom maze layouts dynamically from `Harita.txt` and `Harita2.txt`.
- **Real-Time Console Animation:** Renders the live pathfinding process in the Windows console using `operator<<` overloading and Windows API cursor positioning.

## Project Structure

- `main.cpp` – Entry point that initializes and runs the maze solver.
- `Labirent.hpp` / `Labirent.cpp` – Core maze logic, file reading, movement, and console rendering.
- `Konum.hpp` / `Konum.cpp` – Coordinate structure and directional movement helpers.
- `Stack.hpp` – Custom generic stack data structure.
- `Harita.txt` / `Harita2.txt` – Input maze map files.
- `makefile` – Build configuration for compiling the project.

## How to Run

1. Open the project folder in **Visual Studio** or compile with **g++ (MinGW)** on Windows:
   ```bash
   g++ main.cpp Labirent.cpp Konum.cpp -o maze_solver
