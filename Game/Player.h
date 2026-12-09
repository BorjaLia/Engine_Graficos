#pragma once

#include "Sprite.h"

class Player : public engine::Sprite
{
public:
	Player();
	~Player();

	void Start() override;
	void Update() override;
	
	void OnCollision(engine::Entity2D* other) override;

	void AddAnimation(const engine::Animation& animation);

	const math::Vector2 GetDir() const { return dir; };

private:

	bool queueTeleport = false;
	bool isTeleporting = false;

	bool isRunning = false;
	bool wasRunning = false;

	bool isMoving = false;
	bool wasMoving = false;

	void Move();
	
	void GetInputs();

	void Teleport();

	void UpdateAnimation();

	void ShowPosition();

	float walkSpeed = 25.0f;

	float runMultiplier = 1.75f;

	math::Vector3 dir;

	std::vector<engine::Animation> animations;
};
