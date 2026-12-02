# Quick Start {#quickstart_page}

This is how to very quickly set up a game in `Engine_Graficos`.
For in-depth guides, refer to the [Use Guide](UseGuide.md).

## Where do I start?

Create your game:

```cpp
#pragma once

#include "BaseGame.h"

class Game : public engine::BaseGame
{
public:

	void SetupScenes() override;
};
```

Once you have your game class that inherits from `engine::BaseGame`, you need to add a `engine::Scene` in the SetupScenes() override:

```cpp
void Game::SetupScenes()
{
 	engine::SceneManager::Get()->RegisterScene(new MyScene("SceneName"));
}
```

### What is a scene?

A scene is, in esence, a list of entities for the engine to use. You can have as many or as little as you want, but at least one is neccesary.
Check out the other [documents](index.html) for more info.

For a scene you just need to do this:

```cpp
#pragma once

#include "Scene.h"

	class MyScene : public engine::Scene
	{
	public:
		using Scene::Scene;

		void Setup() override;
	};

```


### What do i do in my scene?

setup your entities using CreateEntity<Type>() inside of the Setup() override

```cpp
void GameplayScene::Setup()
{
    MyEntity* entity = CreateEntity<MyEntity>();
}
```

this will automatically add it to the entities list of the scene.


### What is a "MyEntity"???

"MyEntity" should be an implementation of `engine::Entity`. it doesn't matter if directly or not (for example, `engine::Sprite` also counts)
If you want your own functionality on it, you should create a class that inherits from it and implements its methods. The most useful one to start is `engine::Sprite`:

```h
#pragma once

#include "Sprite.h"

class MySprite : public engine::Sprite
{
public:
	MySprite();
	~MySprite();

	void Start() override;
	void Update() override;
	void Draw() override;
	
	void OnCollision(engine::Entity2D* other) override;
};
```

on your implementations, remember to call the base class functionality:

```cpp
void MySprite::Start()
{
	engine::Sprite::Start();

    //your logic here
}

void MySprite::Update()
{
	engine::Sprite::Update();

    //your logic here
}

void MySprite::Draw()
{
	engine::Sprite::Draw();

    //your logic here
}

void MySprite::OnCollision(engine::Entity2D* other)
{
    // No base method to call

    //your logic here
}
```

You don't NEED to implement every single one. that was just an example with the most useful ones.


### I want it to move!

Do:

```cpp
void MySprite::Update()
{
	engine::Sprite::Update();

    //Save a direction starting on 0
	math::Vector3 dir = math::Vector3::zero(); 

    //Update that direction according to the input
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::W)) dir.y += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::A)) dir.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::S)) dir.y -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::D)) dir.x += 1.0f;

    //Update the position using the Set position and multiplying by delta time
	this->SetPosition(this->GetPosition() + (dir * engine::Time::GetDeltaTime()));
}
```

Done!


### I want some logic to happen every frame!

Imagine this is unity and youre creating a manager that inherits monobehaviour (but instead you inherit `engine::Entity`)

```h
#pragma once

#include "Entity.h"

class Manager : public engine::Entity
{
public:
	Manager();
	~Manager();

	void Start() override;
	void Update() override;
};
```



```cpp
void Manager::Start()
{
	//Don't have to call engine::Entity::Start(), it has none

    //managers start logic here!
}

void Manager::Update()
{
	//Don't have to call engine::Entity::Update(), it has none

    //managers update logic here!
}
```

And if you set it up correctly in the corresponding scene:

```cpp
Manager* entity = CreateEntity<Manager>();
```

then its gonna call Start once when the scene is loaded, and Update every frame.


### Im worried about memory management!

Don't be. The engine handles everything internal on its own. Everything can be set up without manual heap allocation. As long as you:
* add a delete for every new you use
* Don't override base methods without calling the base first, specialy Shutdown methods

You won't have any leaks


### This isn't enough!

Check out [Use Guide](UseGuide.md),

or the  [Architecture & Core Types](Architecture.md).


