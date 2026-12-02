#include "GameScene.h"
#include "Samus.h"
#include <ResourceManager.h>

using namespace math;

void GameScene::Setup()
{
	Samus* samus = CreateEntity<Samus>();

	samus->SetPosition(Vector3(0, 0, 0));
	samus->SetScale(Vector3(11.2f, 13, 0));

	samus->SetTexture(engine::ResourceManager::Get()->GetTexture("res/assets/metroid_zero_mission_sprite_sheet_upgrade_by_omegachaino_dcdl6q7-pre.png"));
	engine::Animation idle = engine::Animation();

	// 51 x 70  -- 9 0
	// 24 5, 36x65
	idle.AddFrame(Rect(Vector2(14, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.AddFrame(Rect(Vector2(80, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.AddFrame(Rect(Vector2(144, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.AddFrame(Rect(Vector2(208, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.AddFrame(Rect(Vector2(273, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.SetLength(0.5f);

	samus->AddAnimation(idle);
}
