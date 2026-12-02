#pragma once

#include "Sprite.h"

class ChozoStatue : public engine::Sprite
{
	enum class AnimationState	// Animations in the order loaded in the scene
	{
		GREEN,
		RED
	};

public:
	ChozoStatue();
	~ChozoStatue();

	void Start() override;
	void Update() override;

	void OnCollision(engine::Entity2D* other) override;

	void AddAnimation(const engine::Animation& animation);

private:

	void Reset(); // Resets the current state to the initial one

	//Stats
	const int maxHealth = 3; // acts as collision limit
	int currentHealth = maxHealth;

	//Collisions
	const float collisionCooldownLimit = 0.25f; // how long between detection collisions
	float currentcollisionCooldown = 0.0f; // cooldown to detect collisions

	bool isColliding = false;
	bool wasColliding = false;

	//Animations
	AnimationState currentAnimation = AnimationState::GREEN;
	std::vector<engine::Animation> animations;
};
