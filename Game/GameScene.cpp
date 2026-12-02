#include <ResourceManager.h>
#include "GameScene.h"
#include "Samus.h"
#include "ChozoStatue.h"
#include "MagentaFilter.h"

using namespace math;

void GameScene::Setup()
{
	Samus* samus = CreateEntity<Samus>();

	samus->SetPosition(Vector3(0, 0, 0));
	samus->SetScale(Vector3(11.2f, 13, 0));

	samus->SetTexture(engine::ResourceManager::Get()->GetTexture("res/assets/metroid_zero_mission_sprite_sheet_upgrade_by_omegachaino_dcdl6q7-pre.png"));
	engine::Animation idle = engine::Animation();

	// 14 0, 56x65
	idle.AddFrame(Rect(Vector2(14, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.AddFrame(Rect(Vector2(80, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.AddFrame(Rect(Vector2(144, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.AddFrame(Rect(Vector2(208, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.AddFrame(Rect(Vector2(273, 0), Vector2(56, 65)), Vector2(816, 979));
	idle.SetLength(0.3f);

	samus->AddAnimation(idle);

	engine::Animation runningLeft = engine::Animation();

	//	13 172, 56x65
	runningLeft.AddFrame(Rect(Vector2(23, 172), Vector2(56, 65)), Vector2(816, 979));
	runningLeft.AddFrame(Rect(Vector2(97, 172), Vector2(56, 65)), Vector2(816, 979));
	runningLeft.AddFrame(Rect(Vector2(260, 172), Vector2(56, 65)), Vector2(816, 979));
	runningLeft.AddFrame(Rect(Vector2(344, 172), Vector2(56, 65)), Vector2(816, 979));
	runningLeft.AddFrame(Rect(Vector2(424, 172), Vector2(56, 65)), Vector2(816, 979));
	runningLeft.SetLength(0.3f);

	samus->AddAnimation(runningLeft);

	engine::Animation runningRight = engine::Animation();

	runningRight.AddFrame(Rect(Vector2(23, 247), Vector2(56, 65)), Vector2(816, 979));
	runningRight.AddFrame(Rect(Vector2(97, 247), Vector2(56, 65)), Vector2(816, 979));
	runningRight.AddFrame(Rect(Vector2(260, 247), Vector2(56, 65)), Vector2(816, 979));
	runningRight.AddFrame(Rect(Vector2(344, 247), Vector2(56, 65)), Vector2(816, 979));
	runningRight.AddFrame(Rect(Vector2(424, 247), Vector2(56, 65)), Vector2(816, 979));
	runningRight.SetLength(0.3f);

	samus->AddAnimation(runningRight);

	ChozoStatue* chozoStatue = CreateEntity<ChozoStatue>();

	chozoStatue->SetPosition(Vector3(-20, 0, 0));
	chozoStatue->SetScale(Vector3(15, 15, 0));

	chozoStatue->SetTexture(engine::ResourceManager::Get()->GetTexture("res/assets/ZeroMission_ChozoStatues.png"));

	engine::Animation normal = engine::Animation();
	normal.AddFrame(Rect(Vector2(2, 0), Vector2(114, 114)), Vector2(250, 114));

	chozoStatue->AddAnimation(normal);

	engine::Animation activated = engine::Animation();
	activated.AddFrame(Rect(Vector2(123, 0), Vector2(125, 114)), Vector2(250, 114));

	chozoStatue->AddAnimation(activated);

	MagentaFilter* magentaFilter = CreateEntity<MagentaFilter>();

	magentaFilter->SetPosition(Vector3(0, 0, 0));
	magentaFilter->SetScale(Vector3(10, 10, 1));
}
