#include "GameManager.h"

#include "SceneManager.h"
#include "MathUtils.h"

int GameManager::playerAmount = 1;

GameManager::GameManager()
{
}

GameManager::~GameManager()
{
}

void GameManager::Initialize()
{
	std::cout << "\nGame manager initialized" << std::endl;
	this->SetDeleteOnSceneChange(false);
}

void GameManager::Start()
{
	std::cout << "\nGame manager start" << std::endl;
	const engine::Scene& currentScene = engine::SceneManager::Get()->GetCurrentScene();

	for (Entity* e : currentScene.GetEntityVector())
	{
		if (Player* p = dynamic_cast<Player*>(e))
		{
			if (playerOne == nullptr)
			{
				playerOne = p;
				std::cout << "\nFound player one!" << std::endl;
			}
			else if (playerTwo == nullptr)
			{
				playerTwo = p;
				std::cout << "\nFound player two!" << std::endl;
			}
			else
			{
				std::cout << "\nFound extra player!" << std::endl;
			}
		}
	}

	if (playerOne == nullptr) std::cout << "\nCouldnt find player!" << std::endl;
}

static int GetNormalDir(float value)
{
	if (value > math::epsilon) return 1;
	if (value < -math::epsilon) return -1;
	return 0;
}

static math::Vector2 GetNormalDir(math::Vector2 dir)
{
	return math::Vector2(GetNormalDir(dir.x), GetNormalDir(dir.y));
}

void GameManager::Update()
{
	if (playerOne == nullptr) return;
}

void GameManager::Draw()
{
}