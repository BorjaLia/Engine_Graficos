#include "MainMenuScene.h"

#include "SceneManager.h"
#include "ResourceManager.h"

#include "Game.h"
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
			std::cout << "Button pressed" << std::endl;
		};
}