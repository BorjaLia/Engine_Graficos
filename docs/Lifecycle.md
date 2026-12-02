# Engine Lifecycle {#lifecycle_page}

This document describes the execution flow of `Engine_Graficos` from the moment `BaseGame::Run()` is called until application shutdown. For details on the classes referenced below, see [Architecture & Core Types](Architecture.md).

## Execution Flow

```mermaid
flowchart TD
    Run["BaseGame::Run()"] --> SetupScenes["BaseGame::SetupScenes()<br/>Register scenes in SceneManager"]
    SetupScenes --> Init["BaseGame::Initialize()<br/>Window → Input → Renderer → ResourceManager → SceneManager"]
    Init --> Queue0["SceneManager::Initialize()<br/>Queues Scene 0"]
    Queue0 --> LoopCheck{"isRunning?"}

    LoopCheck -- Yes --> SysUpdate["System Updates<br/>Window → Input → Renderer"]
    SysUpdate --> EntUpdate["Entity Updates<br/>e->Update() for each entity"]
    EntUpdate --> EntDraw["Entity Rendering<br/>e->Draw() for each entity"]
    EntDraw --> SceneCheck{"queuedScene != nullptr?"}

    SceneCheck -- Yes --> PrevShutdown["currentScene->Shutdown()<br/>Deletes previous scene entities"]
    PrevShutdown --> Swap["Swap currentScene = queuedScene"]
    Swap --> SceneSetup["currentScene->Setup()<br/>Spawns entities via CreateEntity()"]
    SceneSetup --> Sync["Sync BaseGame::entities"]
    Sync --> Pass1["Pass 1: e->Initialize()<br/>Generates GPU buffers"]
    Pass1 --> Pass2["Pass 2: e->Start()<br/>Initializes gameplay logic"]
    Pass2 --> CloseCheck["isRunning = !window.ShouldClose()"]

    SceneCheck -- No --> CloseCheck
    CloseCheck --> LoopCheck

    LoopCheck -- No --> Shutdown["BaseGame::Shutdown()<br/>SceneManager → ResourceManager → Input → Renderer → Window"]
```

## Lifecycle Phases

### 1. Scene Registration (`BaseGame::SetupScenes`)
Called first inside `BaseGame::Run()`, before graphics systems are initialized. The game subclass instantiates its `Scene` objects and registers them via `SceneManager::Get()->RegisterScene(scene)`, assigning sequential zero-based IDs (`0, 1, 2, ...`).

### 2. Engine Initialization (`BaseGame::Initialize`)
Initializes core systems in order:
1. `Window::Initialize()` — Creates the GLFW window and OpenGL context.
2. `Input::Initialize(window)` — Binds input polling to the active window.
3. `Renderer::Initialize(window)` — Initializes OpenGL rendering state and matrices.
4. `ResourceManager::Initialize()` — Creates default fallback resources (`NoTexture` and the default texture `Material`).
5. `SceneManager::Initialize()` — Calls `LoadScene(0)` to queue the first registered scene.

### 3. Main Loop (`while (isRunning)`)
Each frame executes in four stages:
1. **System Updates:** `window.Update()` (which also refreshes `Time`), `input->Update()`, and `renderer->Update()`.
2. **Entity Updates:** Calls `Update()` on every entity in the active scene.
3. **Entity Rendering:** Calls `Draw()` on every entity in the active scene.
4. **Deferred Scene Transition:** Calls `sceneManager->Update(entities)` at the end of the frame, followed by `isRunning = !window.ShouldClose()`.

### 4. Shutdown (`BaseGame::Shutdown`)
Once the main loop exits, the engine tears down subsystems in reverse dependency order so GPU resources are released while the OpenGL context is still valid:
1. `SceneManager::Shutdown()` — Calls `Shutdown()` on every registered scene (deleting any remaining entities) and deletes the `Scene` instances.
2. `ResourceManager::Shutdown()` — Deletes all cached `Material`, `Shader`, and `Texture` resources along with the built-in defaults.
3. `Input::Shutdown()` — Releases input state.
4. `Renderer::Shutdown()` — Cleans up renderer state.
5. `Window::Shutdown()` — Destroys the GLFW window and terminates GLFW.

## Deferred Scene Transitions & Two-Pass Entity Startup

Calling `SceneManager::Get()->LoadScene(index)` does not swap scenes mid-frame. Instead, it queues the target scene so the current frame can safely finish iterating over its active `entities` list without invalidating pointers.

At the end of the frame, `SceneManager::Update()` performs the transition in sequence:
1. **Teardown:** Calls `Shutdown()` on the outgoing scene, deleting all of its entities.
2. **Setup:** Calls `Setup()` on the incoming scene to spawn new entities with `Scene::CreateEntity<T>()`.
3. **Entity Initialization (Pass 1):** Calls `Initialize()` on every entity in the scene (for `Entity2D`, this generates its OpenGL VAO, VBO, and IBO).
4. **Entity Start (Pass 2):** Calls `Start()` on every entity once all entities have been initialized (used by gameplay subclasses for cross-entity setup).