#include "Samus.h"
#include <Input.h>

void Samus::AddAnimation(const engine::Animation& animation)
{
	animations.push_back(animation);
}

void Samus::Start()
{
	SetAnimation(animations[0]);
	wasMoving = false;
}

void Samus::Update()
{
	engine::Sprite::Update();

	math::Vector3 dir = math::Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::A)) dir.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::D)) dir.x += 1.0f;

	if (!wasMoving && dir.x != 0)
	{
		if (dir.x > 0)
			SetAnimation(animations[2]);
		else
			SetAnimation(animations[1]);
	}
	else if (wasMoving && dir.x == 0)
		SetAnimation(animations[0]);

	if (dir.x == 0) wasMoving = false;
	else wasMoving = true;

	this->SetPosition(this->GetPosition() + (dir * SPEED * engine::Time::GetDeltaTime()));
}
