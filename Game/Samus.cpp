#include "Samus.h"
#include <Input.h>

void Samus::AddAnimation(const engine::Animation& animation)
{
	animations.push_back(animation);
}

void Samus::Start()
{
	SetAnimation(animations[0]);
	previousDelta = 0;
}

void Samus::Update()
{
	engine::Sprite::Update();

	math::Vector3 dir = math::Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::A)) dir.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::D)) dir.x += 1.0f;

	if (dir.x < 0 && isCollidingLeft) dir.x = 0;
	if (dir.x > 0 && isCollidingRight) dir.x = 0;

	if (previousDelta != dir.x)
	{
		if (dir.x > 0)
			SetAnimation(animations[2]);
		else if (dir.x < 0)
			SetAnimation(animations[1]);
		else
			SetAnimation(animations[0]);
	}

	previousDelta = dir.x;
	this->SetPosition(this->GetPosition() + (dir * SPEED * engine::Time::GetDeltaTime()));

	isCollidingLeft = false;
	isCollidingRight = false;
}

void Samus::OnCollision(Entity2D* other)
{
	if (other->GetPosition().x > position.x)
		isCollidingRight = true;
	else if (other->GetPosition().x < position.x)
		isCollidingLeft = true;
}
