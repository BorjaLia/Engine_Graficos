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

	engine::Sprite::Update();
}

void ChozoStatue::OnCollision(engine::Entity2D* other)
{
	if (currentHealth <= 0) return;

	if (currentcollisionCooldown > 0)
	{
		currentcollisionCooldown -= engine::Time::GetDeltaTime();

		if (currentcollisionCooldown < 0) currentcollisionCooldown = 0;
		
		return;
	}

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

	currentAnimation = AnimationState::GREEN;
	SetAnimation(animations[static_cast<int>(currentAnimation)]);
}