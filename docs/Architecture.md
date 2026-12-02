 # Architecture & Core Types {#arquitecture_page}

This document outlines the core subsystems, public classes, supporting types, and memory ownership rules of `Engine_Graficos`. For execution order and frame timing, see [Engine Lifecycle](Lifecycle.md).

## Engine Systems

Core engine functionality is divided into subsystems managed by `engine::BaseGame`, along with static utility services exposed across the engine.

| System | Access Pattern | Responsibility |
| :--- | :--- | :--- |
| `engine::Window` | Owned by `BaseGame` | Wraps `GLFWwindow`, handles initialization, framebuffer resize callbacks, frame updates, close state checks, and updates `engine::Time`. |
| `engine::Renderer` | Singleton (`Renderer::Get()`) | Manages OpenGL buffers (`GenerateBuffers`, `UpdateBuffers`), view/projection/MVP matrices, `Draw()` submission, and `ScreenToWorld` / `WorldToScreen` conversion. |
| `engine::Input` | Singleton (`Input::Get()`) | Queries keyboard (`KeyCode`) and mouse (`MouseCode`) input state, as well as mouse screen and world coordinates. |
| `engine::ResourceManager` | Singleton (`ResourceManager::Get()`) | Loads, caches, and owns all `Texture`, `Shader`, and `Material` resources by path/name; supplies built-in fallback assets (`GetNoTexture`, `GetDefaultTextureMaterial`). |
| `engine::SceneManager` | Singleton (`SceneManager::Get()`) | Registers `Scene` instances by index, queues transitions via `LoadScene(int)`, and handles scene teardown, setup, and startup. |
| `engine::CollisionManager` | Singleton (`CollisionManager::Get()`) | Provides AABB-vs-AABB collision checks (`IsCollidingAABB`) and 2D point-in-AABB checks (`IsPointInAABB`). Also calls the OnCollision virtual function for the corresponding entities |
| `engine::Time` | Static (`Time::GetDeltaTime()`) | Exposes elapsed time (`GetTime`) and per-frame delta time (`GetDeltaTime`). Updated internally by `Window`. |
| `engine::File` | Static (`File::ReadFile()`) | Resolves paths relative to a configurable root directory (`SetRootPath`) and reads/writes text or binary files (`FileType`). |

## Core Classes & Types

### Application & Scene

* **`engine::BaseGame`** — Abstract base class that runs the engine loop via `Run()`. Game projects subclass `BaseGame` and override `SetupScenes()` to register scenes with `SceneManager`.
* **`engine::Scene`** — Abstract container that owns a scene's active `Entity` list. Subclasses override `Setup()` and instantiate objects through the templated `CreateEntity<T>(args...)` factory.

### Entity Hierarchy

```mermaid
classDiagram
    class Entity {
        <<abstract>>
        +Vector3 position
        +Vector3 rotation
        +Vector3 scale
        +Initialize()
        +Start()*
        +Update()*
        +Draw()*
    }
    class Entity2D {
        #vao, vbo, ibo
        #glm::mat4 trs
        #Material* material
        #Bounds AABB
        #Color tint
        +Initialize()
        +UpdateTransform()
        +Draw()
    }
    class Shape
    class Sprite {
        #Animation* animation
        +SetTexture(Texture&)
        +SetTextureCoordinates(...)
        +FlipX() / FlipY()
    }

    Entity <|-- Entity2D
    Entity2D <|-- Shape
    Entity2D <|-- Sprite
```

* **`engine::Entity`** — Abstract base for all scene objects. Holds transform vectors (`position`, `rotation`, `scale`) and defines the `Initialize()`, `Start()`, `Update()`, and `Draw()` lifecycle hooks. Derive directly from `Entity` for non-visual logic objects (such as game managers).
* **`engine::Entity2D`** — Extends `Entity` with OpenGL buffers (`vao`, `vbo`, `ibo`), vertex/index storage (`AddVertex`, `AddIndex`, `SetIndex`, `UpdateBufferData`), a `glm::mat4` transform matrix (`trs`), a `Material*`, `Bounds AABB`, and a `utils::Color` tint.
* **`engine::Shape`** — Concrete 2D geometric entity derived from `Entity2D` for custom vertex/colored shapes.
* **`engine::Sprite`** — Textured unit quad (`-0.5` to `0.5` on X and Y) derived from `Entity2D`. Initializes with `ResourceManager::GetNoTexture()` and `ResourceManager::GetDefaultTextureMaterial()`, supports custom UV coordinates, horizontal/vertical flipping (`FlipX`, `FlipY`), and value-based `Animation` playback. Binds its assigned `Texture` to the active `Material` during `Draw()`.

### Rendering & Animation Resources

* **`engine::ResourceManager`** — Single entry point for loading GPU assets (`GetTexture`, `GetShader`, `GetMaterial`). Resolves paths via `File::GetAbsolutePath()` and deduplicates loads automatically. If a texture fails to load, `GetTexture()` returns a built-in 2x2 magenta/black checkerboard (`GetNoTexture()`).
* **`engine::Material`** — Pairs a `Shader*`, a `Texture*`, and a `utils::Color` tint; exposes `Bind()` and `Unbind()`.
* **`engine::Shader`** — Compiles vertex and fragment shader files and caches OpenGL uniform locations (`SetUniform` for `int`, `math::Vector4`, and `glm::mat4`).
* **`engine::Texture`** — Non-copyable OpenGL texture resource managed exclusively by `ResourceManager`. Exposes `Bind()`, `Unbind()`, `GetSize()`, and `IsValid()`.
* **`engine::Animation` & `engine::Frame`** — Lightweight value types storing UV rectangles (`math::UVCoords[4]`) sliced from a spritesheet (`AddFrame`, `AddFrames`) and advancing frames over `Time`.

### Math, Data & Input Types

* **Math (`namespace math`):** `Vector2`, `Vector3`, `Vector4`, `UVCoords`, `Vertex`, `Rect`, `Circle`, and `epsilon`.
* **Bounds & Visuals:** `engine::Bounds` (`min`/`max` `math::Vector3`) and `utils::Color` (normalized `0.0f`–`1.0f` RGBA with static color presets).
* **Input Enums (`namespace engine`):** `KeyCode` (ASCII/GLFW-mapped keyboard keys) and `MouseCode` (`ButtonLeft`, `ButtonRight`, `ButtonMiddle`, `Button0`–`Button7`).

## Ownership & Cleanup Rules

The engine follows a simple rule: **you only `delete` objects you explicitly allocate with `new` in your own game code.** Everything created through or registered with an engine subsystem is cleaned up automatically.

| Category | Created / Acquired Via | Destroyed By | Notes |
| :--- | :--- | :--- | :--- |
| `Scene` | Registered in `SceneManager::RegisterScene()` | `SceneManager::Shutdown()` | Ownership transfers to `SceneManager` on registration. |
| `Entity` | `Scene::CreateEntity<T>(args...)` | `Scene::Shutdown()` | `operator new` is private (`friend class Scene`) and `operator delete` is protected; entities cannot be manually `new`'d or `delete`'d. |
| `Texture`, `Shader`, `Material` | `ResourceManager::Get()->Get...()` | `ResourceManager::Shutdown()` (or `Clear()`) | Returned by reference (`T&`) and cached internally; never delete these pointers/references. |
| `Animation`, `Frame`, Math & Data structs | Stack / value member | Automatic (RAII) | Stored and passed by value; no heap management required. |
| Custom gameplay allocations | Explicit `new` in game classes | Owning game class destructor | Standard C++ ownership—free in your subclass destructor if you allocate raw heap memory. |