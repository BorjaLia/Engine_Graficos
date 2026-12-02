#include "SceneManager.h"
#include "Game.h"

#include "GameScene.h"

void Game::SetupScenes()
{
 	engine::SceneManager::Get()->RegisterScene(new GameScene());
}