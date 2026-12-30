# Real-Time 3D Cloth Simulation (C++ / OpenGL)

![3D Cloth Simulation Demo](cloth-demo.gif)

A real-time 3D cloth physics simulation built from scratch in C++ and modern OpenGL (3.3 Core). The simulation models a procedurally generated cloth mesh (configurable grid resolution and span) subjected to gravity, aerodynamic wind forces, multi-layer distance constraints, and two-sided Blinn-Phong shading.

## Key Features
- **Verlet Integration & Constraint Relaxation:** Simulates particle motion with velocity-free Verlet integration and iterative distance constraints (structural, shear, and bending) to preserve fabric stiffness without spring instability.
- **Aerodynamic Wind Modeling:** Computes per-triangle surface normals and applies area-weighted wind forces proportional to the surface normals for realistic billowing and ripples.
- **Two-Sided Blinn-Phong Shading:** Dynamically recalculates and normalizes vertex normals each frame in C++ and shades both front and back faces in GLSL so folds and creases remain clearly lit.
- **Dynamic GPU Buffer Streaming:** Streams updated particle positions and normals to a single interleaved VBO each frame via `glBufferSubData`.

## Tech Stack
- **Language:** C++
- **Graphics & Math:** OpenGL 3.3 Core, GLSL, GLFW, GLAD, GLM
- **IDE:** Visual Studio

## Build & Run
1. Clone this repository.
2. Open the `.sln` solution file in Visual Studio (configured with GLFW, GLAD, and GLM).
3. Select **x64** (`Debug` or `Release`) and click **Local Windows Debugger** (or press `Ctrl + F5`) to build and run.
