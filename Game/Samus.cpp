#include "Samus.h"

#include "Input.h"
#include "Bounds.h"

Samus::Samus()
{

}

Samus::~Samus()
{

}

void Samus::Start()
{
	std::cout << "Samus start!";
	SetAnimation(animations[static_cast<int>(AnimationState::IDLE)]);
}

void Samus::Update()
{
	CaptureInputs();
	Move();
	UpdateAnimation();

	direction = math::Vector3::zero();
	
	engine::Sprite::Update();
}

void Samus::CaptureInputs()
{
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::A)) direction.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::D)) direction.x += 1.0f;	
}

void Samus::Move()
{
	this->SetPosition(this->GetPosition() + (direction * walkingSpeed * engine::Time::GetDeltaTime()));
}

void Samus::UpdateAnimation()
{
	AnimationState newAnimationState = currentAnimation;

	if (direction.x < 0)
	{
		newAnimationState = AnimationState::RUNNING_LEFT;
	}
	else if (direction.x > 0)
	{
		newAnimationState = AnimationState::RUNNING_RIGHT;
	}
	else
	{
		newAnimationState = AnimationState::IDLE;
	}

	if (newAnimationState != currentAnimation)
	{
		currentAnimation = newAnimationState;
		SetAnimation(animations[static_cast<int>(currentAnimation)]);
	}
}

void Samus::OnCollision(engine::Entity2D* other)
{
	math::Vector3 thisPos = this->GetPosition();
	math::Vector3 otherPos = other->GetPosition();

	math::Vector3 thisScale = this->GetScale();
	math::Vector3 otherScale = other->GetScale();

	engine::Bounds thisBounds = this->GetBounds();
	engine::Bounds otherBounds= other->GetBounds();

	math::Vector3 newPos = thisPos;

	if (thisPos.x < otherPos.x)
	{
		newPos.x = otherPos.x + otherBounds.min.x - thisBounds.max.x;
	}
	else
	{
		newPos.x = otherPos.x + otherBounds.max.x - thisBounds.min.x;
	}

	this->SetPosition(newPos);
}

void Samus::AddAnimation(const engine::Animation& animation)
{
	engine::Animation newAnim = animation;
	animations.push_back(newAnim);
}