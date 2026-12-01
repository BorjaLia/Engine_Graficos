# Architecture & Core Types {#arquitecture_page}

This document outlines the core subsystems, public classes, supporting types, and memory ownership rules of `Engine_Graficos`. For execution order and frame timing, see [Engine Lifecycle](Lifecycle.md).

## Engine Systems

Core engine functionality is divided into subsystems managed by `engine::BaseGame`, along with static utility services exposed across the engine.

| System | Access Pattern | Responsibility |
| :--- | :--- | :--- |
| `engine::Window` | Owned by `BaseGame` | Wraps `GLFWwindow`, handles initialization, framebuffer resize callbacks, frame updates, close state checks, and updates `engine::Time`. |
| `engine::Renderer` | Singleton (`Renderer::Get()`) | Manages OpenGL buffers (`GenerateBuffers`, `UpdateBuffers`), view/projection/MVP matrices, `Draw()` submission, and `ScreenToWorld` / `WorldToScreen` conversion. |
| `engine::Input` | Singleton (`Input::Get()`) | Queries keyboard (`KeyCode`) and mouse (`MouseCode`) input state, as well as mouse screen and world coordinates. |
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
* **`engine::Sprite`** — Textured unit quad (`-0.5` to `0.5` on X and Y) derived from `Entity2D`. Supports texture assignment, custom UV coordinates, horizontal/vertical flipping (`FlipX`, `FlipY`), and frame-based `Animation` playback.

### Rendering & Animation Resources

* **`engine::Material`** — Pairs a `Shader*`, a `Texture*`, and a `utils::Color` tint; exposes `Bind()` and `Unbind()`.
* **`engine::Shader`** — Compiles vertex and fragment shader files and caches OpenGL uniform locations (`SetUniform` for `int`, `math::Vector4`, and `glm::mat4`).
* **`engine::Texture`** — Loads image assets into OpenGL textures, exposes dimensions via `GetSize()`, and binds to texture slots.
* **`engine::Animation` & `engine::Frame`** — Stores UV rectangles (`math::UVCoords[4]`) sliced from a spritesheet (`AddFrame`, `AddFrames`) and advances frames over `Time`.

### Math, Data & Input Types

* **Math (`namespace math`):** `Vector2`, `Vector3`, `Vector4`, `UVCoords`, `Vertex`, `Rect`, `Circle`, and `epsilon`.
* **Bounds & Visuals:** `engine::Bounds` (`min`/`max` `math::Vector3`) and `utils::Color` (normalized `0.0f`–`1.0f` RGBA with static color presets).
* **Input Enums (`namespace engine`):** `KeyCode` (ASCII/GLFW-mapped keyboard keys) and `MouseCode` (`ButtonLeft`, `ButtonRight`, `ButtonMiddle`, `Button0`–`Button7`).

## Ownership & Cleanup Rules

| Object | Created By | Destroyed By | Notes |
| :--- | :--- | :--- | :--- |
| `Scene` | Game (`BaseGame::SetupScenes`) | `SceneManager::Shutdown()` | Registered scenes are deleted automatically on engine shutdown. |
| `Entity` | `Scene::CreateEntity<T>()` | `Scene::Shutdown()` | `Entity::operator new` is private (`friend class Scene`) and `operator delete` is protected; never `new` or `delete` entities manually. |
| `Material` | `Entity2D` subclass (e.g., `Sprite`) | `Entity2D::~Entity2D()` | Freed automatically when the owning `Entity2D` is destroyed. |
| `Texture` & `Animation` | Game / `Sprite` subclass | Owning subclass destructor | `Sprite::~Sprite()` does not delete user-allocated `Texture*` or `Animation*` pointers; subclasses must free them manually. |