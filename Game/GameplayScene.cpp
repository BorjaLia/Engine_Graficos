#include "GameplayScene.h"

#include "ResourceManager.h"

#include "Samus.h"
#include "ChozoStatue.h"
#include "MagentaFilter.h"

void GameplayScene::Setup()
{
#pragma region Samus Setup
	// =============================== SAMUS

	//Add samus to the scene list
	Samus* samus = CreateEntity<Samus>();

	samus->SetPosition(math::Vector3(0.0f, 0.0f, 0.0f));
	samus->SetScale(math::Vector3(20.0f, 20.0f, 1.0f));
	samus->SetBounds(engine::Bounds(samus->GetScale() * 2.0f));

	//Load the texture with ResourceManager
	engine::Texture& samusTexture = engine::ResourceManager::Get()->GetTexture("res/assets/MetroidZeroSpriteSheet.png");
	samus->SetTexture(samusTexture);

	math::Vector3 samusTextureSize = samusTexture.GetSize();

	//Idle anim
	engine::Animation idleAnim = engine::Animation(0.5f);
	idleAnim.AddFrames(math::Rect(math::Vector2(0.0f, 5.0f), math::Vector2(323.0f, 65.0f)), samusTextureSize, 5);

	samus->AddAnimation(idleAnim);

	//Run Left anim
	engine::Animation runningLeftAnim = engine::Animation(1.0f);
	runningLeftAnim.AddFrames(math::Rect(math::Vector2(0.0f, 176.0f), math::Vector2(samusTextureSize.x, 61.0f)), samusTextureSize, 10);
	samus->AddAnimation(runningLeftAnim);

	//Run Right anim
	engine::Animation runningRightAnim = engine::Animation(1.0f);
	runningRightAnim.AddFrames(math::Rect(math::Vector2(0.0f, 253.0f), math::Vector2(samusTextureSize.x, 61.0f)), samusTextureSize, 10);
	samus->AddAnimation(runningRightAnim);

#pragma endregion

#pragma region Chozo Setup
	// =============================== CHOZO

	ChozoStatue* chozoStatue = CreateEntity<ChozoStatue>();

	chozoStatue->SetPosition(math::Vector3(50.0f, 0.0f, 0.0f));
	chozoStatue->SetScale(math::Vector3(20.0f, 20.0f, 1.0f));
	chozoStatue->SetBounds(engine::Bounds(chozoStatue->GetScale() * 2.0f));

	//Load the texture with ResourceManager
	engine::Texture& chozoStatueTexture = engine::ResourceManager::Get()->GetTexture("res/assets/ChozoStatues.png");
	chozoStatue->SetTexture(chozoStatueTexture);

	math::Vector3 chozoStatueTextureSize = chozoStatueTexture.GetSize();

	//Green anim
	engine::Animation greenAnim = engine::Animation(0.5f);
	greenAnim.AddFrame(math::Rect(math::Vector2(2.0f, 4.0f), math::Vector2(114.0f, 108.0f)), chozoStatueTextureSize);
	chozoStatue->AddAnimation(greenAnim);

	//Red anim
	engine::Animation redAnim = engine::Animation(0.5f);
	redAnim.AddFrame(math::Rect(math::Vector2(123.0f,4.0f), math::Vector2(125.0f,108.0f)), chozoStatueTextureSize);
	chozoStatue->AddAnimation(redAnim);
#pragma endregion

#pragma region Magenta Filter Setup

	// =============================== MAGENTA FILTER

	MagentaFilter* magentaFilter = CreateEntity<MagentaFilter>();

	magentaFilter->SetPosition(math::Vector3(0.0f, 0.0f, 0.0f));
	magentaFilter->SetScale(math::Vector3(100.0f, 100.0f, 1.0f));
	magentaFilter->SetBounds(engine::Bounds(magentaFilter->GetScale() * 2.0f));


#pragma endregion
}