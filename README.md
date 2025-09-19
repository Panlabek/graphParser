# Graph Parser & Algorithms in C

A complete playground for **graph theory** implemented in pure **C**.
This project combines a **custom graph parser** with implementations of classical algorithms such as **Bellman–Ford** and **Reverse DFS (rDFS)**, showcasing both low-level programming skills and high-level algorithm design.
---
## ✨ Features

- **Custom Graph Parser**
  - Reads graphs from human-readable `.txt` files with vertices, edges, and weights.
  - Handles both directed and undirected graphs, including graphs with **negative weights**.
  - Robust input scanning via a self-written lexer (`scanner.c` / `scanner.h`).
- **Graph Representation**
  - Efficient in-memory structures for vertices and weighted edges.
  - Dynamic memory allocation with safe cleanup routines.
  - Utility functions to print, validate, and debug graphs.
- **Implemented Algorithms**
  - 🔹 **Bellman–Ford Shortest Path**
    - Finds shortest paths from a single source.
    - Works with **negative edge weights**.
    - Detects **negative cycles** (critical in finance, routing, and optimization problems).
  - 🔹 **Reverse Depth-First Search (rDFS)**
    - Traverses the transposed graph.
  - 🔹 **Relaxation & Initialization utilities**
    - Modular functions (`Relax`, `InitSingleSource`) following textbook algorithm design.
---
## ⚙️ Build & Run

### Using **CMake** (recommended)
```bash
cmake -S . -B build
cmake --build build
./build/grafy mojgraf1.txt