# Engine_Graficos

## About

A custom C++ OpenGL graphics engine built as a dynamic library (`DLL`).
Designed to be paired with a separate game executable (`EXE`).


## ----------------------------------
## [QUICK START GUIDE - STEFANO CLICK HERE](docs/QuickStart.md)    
## ----------------------------------



## Documentation

* [Architecture & Core Types](docs/Architecture.md) — Engine subsystems, class hierarchy, math/data types, and memory ownership rules.
* [Engine Lifecycle](docs/Lifecycle.md) — Execution flow from startup through the main loop, deferred scene transitions, and shutdown.
* [Use Guide](docs/UseGuide.md) — Step-by-step guide to creating games, scenes, entities, sprites, and handling collisions.

## Overview

`Engine_Graficos` provides a clean separation between engine systems and gameplay code:

* **Entry Point (`engine::BaseGame`)** — Owns the main loop and coordinates initialization, per-frame updates, rendering, and shutdown. Game projects subclass `BaseGame` and register their scenes in `SetupScenes()`.
* **Scenes (`engine::Scene`)** — Self-contained entity containers managed by `engine::SceneManager`. Each scene spawns its own objects inside `Setup()` using `CreateEntity<T>()`.
* **Entities (`engine::Entity`)** — Base class for all objects in a scene, ranging from non-visual logic controllers (`Entity`) to OpenGL-backed 2D geometry (`Entity2D`, `Shape`) and animated textured quads (`Sprite`).

## Core Subsystems

* `engine::Window` — GLFW window interface for management, framebuffer resizing, and frame timing updates.
* `engine::Renderer` — OpenGL buffer management, MVP/view/projection matrices, draw submission, and screen/world coordinate conversion.
* `engine::Input` — Keyboard (`KeyCode`), mouse button (`MouseCode`), and screen/world cursor position queries.
* `engine::ResourceManager` — Centralized caching and lifetime management for `Texture`, `Shader`, and `Material` assets.
* `engine::SceneManager` — Scene registration, index-based loading, and deferred scene transitions.
* `engine::CollisionManager` — AABB-vs-AABB and point-in-AABB collision checks, with corresponding callbacks.
* `engine::Time` — Static utility for delta time and other time information.
* `engine::File` — Static utility for file I/O.

## Authors

[Borja Lia](https://github.com/BorjaLia)

[Santino Verrua](https://github.com/LordMungi)