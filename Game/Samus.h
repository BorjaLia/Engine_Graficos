#pragma once

#include "Sprite.h"

class Samus : public engine::Sprite
{
	enum class AnimationState	// Animations in the order loaded in the scene
	{
		IDLE = 0,
		RUNNING_LEFT = 1,
		RUNNING_RIGHT = 2
	};

public:
	Samus();
	~Samus();

	void Start() override;
	void Update() override;

	void OnCollision(engine::Entity2D* other) override;

	void AddAnimation(const engine::Animation& animation);

private:

	void CaptureInputs(); // Updates the direction according to the inputs
	void ValidateDirection(); // Validates the direction if any collisions are happening
	void Move(); // Updates the position according to the direction
	void UpdateAnimation(); // Updates the current animation according to the movement direction

	// Collisions
	int collisionSide = 0; // -1 collision on left, 1 collision on right, 0 no collision

	//Movement
	math::Vector3 direction = math::Vector3::zero();
	float walkingSpeed = 50.0f;

	//Animations
	AnimationState currentAnimation = AnimationState::IDLE;
	std::vector<engine::Animation> animations;
};
