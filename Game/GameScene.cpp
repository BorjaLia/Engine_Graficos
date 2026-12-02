#include "GameScene.h"
#include "Samus.h"

void GameScene::Setup()
{
	Samus* samus = CreateEntity<Samus>();

	samus->SetPosition(math::Vector3(0, 0, 0));
	samus->SetScale(math::Vector3(10, 10, 10));
}
