#include "BaseGame.h"

#include "Entity.h"
#include "Entity2D.h"

#include<random>

engine::BaseGame::BaseGame()
{

}

engine::BaseGame::~BaseGame()
{

}

void engine::BaseGame::Run()
{
	srand(time(nullptr));

	SetupScenes();

	Initialize();

	while (isRunning)
	{
		window.Update();
		input->Update();
		renderer->Update();

		for (Entity* e : entities)
		{
			e->Update();
		}

		collisionManager->Update();

		for (Entity* e : entities)
		{
			e->Draw();
		}

		sceneManager->Update(entities);

		isRunning = !window.ShouldClose();
	}

	Shutdown();
}

void engine::BaseGame::Initialize()
{
	window.Initialize();
	input->Initialize(window);
	renderer->Initialize(window);
	resourceManager->Initialize();
	sceneManager->Initialize();
	collisionManager->Initialize(&entities);
}

void engine::BaseGame::Shutdown()
{
	sceneManager->Shutdown();
	resourceManager->Shutdown();
	input->Shutdown();
	renderer->Shutdown();
	window.Shutdown();
}