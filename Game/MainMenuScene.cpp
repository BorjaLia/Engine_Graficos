#include "MainMenuScene.h"

#include "SceneManager.h"
#include "ResourceManager.h"

#include "Game.h"
#include "Button.h"
#include "GameManager.h"

void MainMenuScene::Setup()
{
	GameManager* manager = CreateEntity<GameManager>();

	Button* onePlayerButton = CreateEntity<Button>();

	onePlayerButton->SetPosition(math::Vector3(-10.0f, 0.0f, 0.0f));
	onePlayerButton->SetScale(math::Vector3(20.0f, 10.0f, 1.0f));

	onePlayerButton->SetupTextures(
		engine::ResourceManager::Get()->GetTexture("res/assets/Button.png"),
		engine::ResourceManager::Get()->GetTexture("res/assets/ButtonHovered.png"),
		engine::ResourceManager::Get()->GetTexture("res/assets/ButtonClick.png"));

	onePlayerButton->onClick = []()
		{
			GameManager::SetPlayerCount(1);
			engine::SceneManager::Get()->LoadScene(1);
			std::cout << "One player selected" << std::endl;
		};

	Button* twoPlayerButton = CreateEntity<Button>();

	twoPlayerButton->SetPosition(math::Vector3(-10.0f, -15.0f, 0.0f));
	twoPlayerButton->SetScale(math::Vector3(20.0f, 10.0f, 1.0f));

	twoPlayerButton->SetupTextures(
		engine::ResourceManager::Get()->GetTexture("res/assets/Button.png"),
		engine::ResourceManager::Get()->GetTexture("res/assets/ButtonHovered.png"),
		engine::ResourceManager::Get()->GetTexture("res/assets/ButtonClick.png"));

	twoPlayerButton->onClick = []()
		{
			GameManager::SetPlayerCount(2);
			engine::SceneManager::Get()->LoadScene(1);
			std::cout << "Two player selected" << std::endl;
		};
}