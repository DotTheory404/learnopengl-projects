# P0 — Textured 2D Scene Composition

A basic OpenGL 4.6 project in C++23 that renders a small 2D scene (two overlapping stars and a snowman built from circles) to practice GPU resource management, shader uniforms, depth testing, and aspect-ratio scaling without transformation matrices.

## Tech Stack
- **Language / Build:** C++23, CMake, Ninja, MSVC
- **Graphics & Math:** OpenGL 4.6 (Core Profile), GLSL 460, GLM
- **Windowing & Utilities:** GLFW, GLAD, `stb_image`
- **Debugging:** OpenGL Debug Output (`GL_DEBUG_OUTPUT`), RenderDoc

## What Was Built
- **Procedural 2D Geometry (`StarMesh`):** generated 5-pointed star and circle meshes using polar coordinates (`cos`/`sin`), indexed triangles, and mapped UV coordinates.
- **RAII GPU Buffers (`GpuMesh`):** wrapped `VAO`, `VBO`, and `EBO` in a move-only C++ class (Rule of 5) with automatic cleanup.
- **Shared Core Modules (`common/`):** extracted `GlfwContext` (with V-Sync via `glfwSwapInterval(1)`), `Texture2D` (with `srgb` option for future gamma workflows), and `Shader` (DSA `glProgramUniform*`, uniform caching, one-time `-1` warnings, and atomic `reload()`).
- **Scene & Depth Testing:** composed 7 draw calls with `GL_DEPTH_TEST` so closer objects correctly overlap farther ones regardless of draw order.
- **Aspect-Ratio Scaling & Hot-Reload:** kept shapes from stretching on window resize via per-frame `uAspectScale`, and added shader hot-reload on key `R`.
- **RenderDoc Baseline:** captured and verified 7 `glDrawElements` calls, depth buffer clearing/overlaps, `SRGB` texture format, and per-draw uniform changes (serving as the "before instancing" reference for later projects).

## Project Structure
```text
P0/
├── assets/          # galaxy.jpeg, test.jpg
├── shaders/         # quad.vert, quad.frag
├── src/
│   ├── GpuMesh.h/.cpp
│   ├── StarMesh.h/.cpp
│   └── main.cpp
├── CMakeLists.txt
└── README.md
