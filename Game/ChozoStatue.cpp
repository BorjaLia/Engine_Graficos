#include "ChozoStatue.h"
#include <Input.h>

void ChozoStatue::TriggerStatue()
{
	timesTriggered++;
	if (timesTriggered >= 3)
		SetAnimation(animations[1]);
}

void ChozoStatue::Start()
{
	SetAnimation(animations[0]);
}

void ChozoStatue::Update()
{
	Sprite::Update();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::B))
	{
		SetAnimation(animations[0]);
		timesTriggered = 0;
	}

	if (isColliding && !wasColliding)
		TriggerStatue();

	wasColliding = isColliding;
	isColliding = false;
}

void ChozoStatue::OnCollision(Entity2D* other)
{
	isColliding = true;
}

void ChozoStatue::AddAnimation(const engine::Animation& animation)
{
	animations.push_back(animation);
}