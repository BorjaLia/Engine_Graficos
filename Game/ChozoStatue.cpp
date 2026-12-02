#include "ChozoStatue.h"

#include "Input.h"
#include "Time.h"

ChozoStatue::ChozoStatue()
{
}

ChozoStatue::~ChozoStatue()
{
}

void ChozoStatue::Start()
{
	std::cout << "Chozo start!";
	SetAnimation(animations[static_cast<int>(AnimationState::GREEN)]);
}

void ChozoStatue::Update()
{
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::B))
	{
		Reset();
	}

	if (currentcollisionCooldown > 0)
	{
		currentcollisionCooldown -= engine::Time::GetDeltaTime();

		if (currentcollisionCooldown < 0) currentcollisionCooldown = 0;
	}

	wasColliding = isColliding;
	isColliding = false;

	engine::Sprite::Update();
}

void ChozoStatue::OnCollision(engine::Entity2D* other)
{
	bool currentlyColliding = (isColliding || wasColliding);

	isColliding = true;

	if (currentlyColliding) return;

	if (currentHealth <= 0) return;

	if (currentcollisionCooldown > 0) return;


	currentcollisionCooldown = collisionCooldownLimit;

	std::cout << "ChozoStatue has taken a hit!" << std::endl;

	currentHealth--;

	if (currentHealth == 0)
	{
		currentAnimation = AnimationState::RED;
		SetAnimation(animations[static_cast<int>(currentAnimation)]);
	}
}

void ChozoStatue::AddAnimation(const engine::Animation& animation)
{
	engine::Animation newAnim = animation;
	animations.push_back(newAnim);
}

void ChozoStatue::Reset()
{
	currentHealth = maxHealth;

	currentcollisionCooldown = 0.0f;

	currentAnimation = AnimationState::GREEN;
	SetAnimation(animations[static_cast<int>(currentAnimation)]);
}