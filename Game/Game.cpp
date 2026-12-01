#include "SceneManager.h"
#include "Game.h"

#include "MainMenuScene.h"
#include "GameplayScene.h"

void Game::SetupScenes()
{
 	engine::SceneManager::Get()->RegisterScene(new MainMenuScene("MainMenuScene"));
 	engine::SceneManager::Get()->RegisterScene(new GameplayScene("GameplayScene"));
}