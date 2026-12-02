# Usage Guide {#guide_page}

This guide walks through building a game with `Engine_Graficos`—from wiring up your application entry point and registering scenes to creating entities, loading assets, and handling input and collisions.

For subsystem details and full class diagrams, see [Architecture & Core Types](Architecture.md) and [Engine Lifecycle](Lifecycle.md).

## Coming from Unity?

If you have worked with Unity before, most concepts in `Engine_Graficos` map cleanly to familiar equivalents. The main structural difference is that this engine uses **class inheritance** (`Entity` → `Entity2D` → `Sprite`) rather than a component system (`GameObject` + `MonoBehaviour`).

| Unity Concept | `Engine_Graficos` Equivalent | Notes |
| :--- | :--- | :--- |
| Build Settings (Scene List) | `BaseGame::SetupScenes()` | Register scenes in order; index `0` loads automatically on startup. |
| Scene hierarchy / Inspector | `Scene::Setup()` | Spawn and configure initial entities in code via `CreateEntity<T>()`. |
| `GameObject` + `MonoBehaviour` | `Entity` / `Entity2D` / `Sprite` | Logic and rendering live on the entity class hierarchy itself. |
| `Instantiate()` | `Scene::CreateEntity<T>(args...)` | Factory method on `Scene`; entities cannot be `new`'d directly. |
| `Awake()` | `Entity::Initialize()` | Pass 1 on scene load (creates OpenGL buffers for `Entity2D`). |
| `Start()` | `Entity::Start()` | Pass 2 on scene load; safe for cross-entity lookups. |
| `Update()` | `Entity::Update()` | Called once per frame before `Draw()`. |
| `SceneManager.LoadScene()` | `SceneManager::Get()->LoadScene(index)` | Deferred until the end of the current frame. |
| `FindFirstObjectByType<T>()` | Iterate `GetCurrentScene().GetEntityVector()` | Use `dynamic_cast<T*>` inside `Start()`. |
| `Resources.Load<Texture2D>()` | `ResourceManager::Get()->GetTexture(path)` | Cached by path and returned by reference (`Texture&`). |
| `Time.deltaTime` | `engine::Time::GetDeltaTime()` | Returns elapsed seconds since the previous frame. |
| `Input.GetKey()` / `GetMouseButton()` | `Input::Get()->IsKeyPressed()` / `IsMouseButtonPressed()` | Polls current held state using `KeyCode` and `MouseCode`. |

---

## 1. Entry Point & Registering Scenes (`BaseGame`)

Create a subclass of `engine::BaseGame` and override `SetupScenes()` to register every scene in your game. Scenes receive zero-based indices in registration order (`0`, `1`, `2`, ...), and scene `0` is queued automatically when the engine initializes.

**`Game.h`**
```cpp
#pragma once
#include "BaseGame.h"

class Game : public engine::BaseGame
{
public:
    void SetupScenes() override;
};
```

**`Game.cpp`**
```cpp
#include "Game.h"
#include "SceneManager.h"
#include "MainMenuScene.h"
#include "GameplayScene.h"

void Game::SetupScenes()
{
    engine::SceneManager::Get()->RegisterScene(new MainMenuScene("MainMenuScene"));   // Index 0
    engine::SceneManager::Get()->RegisterScene(new GameplayScene("GameplayScene"));   // Index 1
}
```

**`main.cpp`**
```cpp
#include "Game.h"

int main()
{
    Game game;
    game.Run();
    return 0;
}
```

---

## 2. Creating & Populating Scenes (`Scene`)

Each scene subclasses `engine::Scene`, inherits its constructor with `using Scene::Scene;`, and overrides `Setup()`. Inside `Setup()`, spawn entities with `CreateEntity<T>(args...)` and configure their initial transforms, assets, or callbacks.

**`MainMenuScene.h`**
```cpp
#pragma once
#include "Scene.h"

class MainMenuScene : public engine::Scene
{
public:
    using Scene::Scene;

    void Setup() override;
};
```

**`MainMenuScene.cpp`**
```cpp
#include "MainMenuScene.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "Button.h"

void MainMenuScene::Setup()
{
    Button* playButton = CreateEntity<Button>();

    playButton->SetPosition(math::Vector3(-10.0f, 0.0f, 0.0f));
    playButton->SetScale(math::Vector3(20.0f, 10.0f, 1.0f));

    playButton->SetupTextures(
        engine::ResourceManager::Get()->GetTexture("res/assets/Button.png"),
        engine::ResourceManager::Get()->GetTexture("res/assets/ButtonHovered.png"),
        engine::ResourceManager::Get()->GetTexture("res/assets/ButtonClick.png"));

    playButton->onClick = []()
    {
        engine::SceneManager::Get()->LoadScene(1);
    };
}
```

> **Note:** Calling `SceneManager::Get()->LoadScene(index)` queues the transition for the end of the current frame, so the active scene can finish updating and drawing safely before being torn down.

---

## 3. Creating Entities

Choose your base class depending on whether the object needs to render:

* **`engine::Entity`** — Non-visual logic objects (controllers, managers, spawners).
* **`engine::Shape`** — Custom-vertex 2D geometry (`Entity2D` subclass).
* **`engine::Sprite`** — Textured 2D quads with optional spritesheet animation (`Entity2D` subclass).

### Non-Visual Entities & Cross-Entity Lookups

Derive directly from `engine::Entity` and leave `Draw()` empty. Because the engine runs `Initialize()` on every entity before calling `Start()` on any entity, **`Start()` is the right place to look up other entities in the scene** (similar to calling `FindFirstObjectByType` in Unity's `Start()`).

```cpp
#include "Entity.h"
#include "SceneManager.h"
#include "Player.h"

class GameManager : public engine::Entity
{
public:
    void Start() override
    {
        const engine::Scene& currentScene = engine::SceneManager::Get()->GetCurrentScene();

        for (Entity* e : currentScene.GetEntityVector())
        {
            if (Player* p = dynamic_cast<Player*>(e))
            {
                player = p;
                break;
            }
        }
    }

    void Update() override
    {
        if (!player) return;
        // Read player state and drive game logic
    }

    void Draw() override {}

private:
    Player* player = nullptr;
};
```

### Visual Entities (`Sprite`)

When subclassing `engine::Sprite`:
1. **Call base hooks:** Call `Sprite::Start()` and `Sprite::Update()` in your overrides so sprite internals and animations keep running.
2. **Set your transform:** Always call `SetPosition()`, `SetRotation()`, `SetScale()`, or `UpdateTransform()` at least once so the `trs` model matrix is built.
3. **Sync `AABB` bounds if using collisions:** `Entity2D::AABB` defaults to `[-1, 1]` and is not automatically resized when scale changes. Update `this->AABB` (for example, to `±scale * 0.5f` for a unit quad `Sprite`) before running collision checks.

```cpp
#include "Button.h"
#include "CollisionManager.h"

void Button::Start()
{
    Sprite::Start();
    currentState = State::Nothing;
    UpdateBounds();
}

void Button::Update()
{
    Sprite::Update();

    bool isMouseOver = engine::CollisionManager::Get()->IsPointInAABB(
        this->GetPosition(), this->AABB, input->GetMouseWorldPosition());
    bool isClicking = input->IsMouseButtonPressed(engine::MouseCode::ButtonLeft);

    // Handle hover / click state transitions and invoke onClick()
}

void Button::UpdateBounds()
{
    math::Vector2 scale = this->GetScale();
    math::Vector2 halfSize(std::abs(scale.x) * 0.5f, std::abs(scale.y) * 0.5f);

    this->AABB.min = -halfSize;
    this->AABB.max = halfSize;
}
```

---

## 4. Textures & Animations

### Loading Textures
Acquire textures through `ResourceManager::Get()->GetTexture(path)`. Paths are resolved via `File::GetAbsolutePath()`, loaded once, and cached for reuse across any number of sprites. If a file cannot be found, the engine automatically returns a 2×2 magenta/black checkerboard fallback (`GetNoTexture()`).

```cpp
engine::Texture& tex = engine::ResourceManager::Get()->GetTexture("res/assets/spritesheet.png");
mySprite->SetTexture(tex);
```

### Creating & Playing Animations
`engine::Animation` is a value type—create it on the stack or store it directly in a `std::vector<engine::Animation>` on your `Sprite` subclass. Slice frames from a spritesheet using `AddFrames()`:

```cpp
// Horizontal strip: 2 frames inside a 400x246 region of a 1200x1233 sheet (0.5s total duration)
engine::Animation idleAnim(0.5f);
idleAnim.AddFrames(
    math::Rect(math::Vector2(0.0f, 0.0f), math::Vector2(400.0f, 246.0f)),
    math::Vector2(1200.0f, 1233.0f),
    2
);

// 2D grid: 6 columns x 5 rows across the full 1200x1233 sheet (1.5s total duration)
engine::Animation runAnim(1.5f);
runAnim.AddFrames(
    math::Rect(math::Vector2(0.0f, 0.0f), math::Vector2(1200.0f, 1233.0f)),
    math::Vector2(1200.0f, 1233.0f),
    math::Vector2(6.0f, 5.0f)
);
```

Inside your `Sprite` subclass:
* Call `SetAnimation(anim)` (protected) to start or switch animations, and `ClearAnimation()` to stop playback.
* Adjust playback speed with `animation.SetSpeed(multiplier)`.
* Mirror the sprite horizontally or vertically with `SetFlipX(bool)` / `SetFlipY(bool)` (or toggle with `FlipX()` / `FlipY()`).

---

## 5. Input, Time & Collisions

### Keyboard & Mouse Input
`engine::Input` reports real-time held state (like Unity's `Input.GetKey` / `Input.GetMouseButton`):

```cpp
auto* input = engine::Input::Get();
float dt = static_cast<float>(engine::Time::GetDeltaTime());

math::Vector3 dir = math::Vector3::zero();
if (input->IsKeyPressed(engine::KeyCode::W)) dir.y += 1.0f;
if (input->IsKeyPressed(engine::KeyCode::S)) dir.y -= 1.0f;
if (input->IsKeyPressed(engine::KeyCode::A)) dir.x -= 1.0f;
if (input->IsKeyPressed(engine::KeyCode::D)) dir.x += 1.0f;

SetPosition(GetPosition() + (dir * speed * dt));
```

To detect a single press or release (equivalent to Unity's `GetKeyDown` / `GetKeyUp`), compare against a boolean tracking the previous frame's state:

```cpp
bool isPressed = input->IsKeyPressed(engine::KeyCode::Space);
if (isPressed && !wasPressed)
{
    // Trigger once on press
}
wasPressed = isPressed;
```

For pointer interaction in world space (for example, hovering buttons or clicking targets), use `input->GetMouseWorldPosition()`.

### Collision Checks
Use `engine::CollisionManager::Get()` for AABB checks:

```cpp
auto* collisions = engine::CollisionManager::Get();

// Entity-vs-Entity AABB overlap
if (collisions->IsCollidingAABB(*entityA, *entityB))
{
    // Handle collision
}

// Point-vs-Entity AABB check (e.g., mouse cursor)
math::Vector2 mouseWorld = engine::Input::Get()->GetMouseWorldPosition();
if (collisions->IsPointInAABB(*button, mouseWorld))
{
    // Cursor is inside button bounds
}
```

---

## 6. Memory Management Checklist

The engine manages all scene, entity, and GPU asset lifetimes automatically. As a rule of thumb: **only `delete` memory you explicitly allocate with `new` in your own gameplay classes.**

* **Do** spawn entities exclusively through `Scene::CreateEntity<T>(args...)`—`Scene::Shutdown()` deletes them on scene change and exit.
* **Do** register scenes with `SceneManager::Get()->RegisterScene(new MyScene(...))`—`SceneManager::Shutdown()` deletes them on exit.
* **Do** load textures, shaders, and materials through `ResourceManager::Get()` and store `Animation` by value.
* **Do not** manually `delete` any `Scene*`, `Entity*`, `Texture*`, `Shader*`, or `Material*` obtained from or handed to the engine.

For the full ownership table, see [Ownership & Cleanup Rules](Architecture.md#ownership--cleanup-rules).