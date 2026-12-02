#include "SceneManager.h"
#include "Game.h"

#include "GameplayScene.h"

void Game::SetupScenes()
{
 	engine::SceneManager::Get()->RegisterScene(new GameplayScene("GameplayScene"));
}