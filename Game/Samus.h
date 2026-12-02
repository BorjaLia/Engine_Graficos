#pragma once
#include "Sprite.h"

class Samus : public engine::Sprite
{
private:
	const float SPEED = 50;

	float previousDelta;

	bool isCollidingLeft = false;
	bool isCollidingRight = false;
	std::vector<engine::Animation> animations;

public:
	void Start() override;
	void Update() override;

	void OnCollision(Entity2D* other) override;

	void AddAnimation(const engine::Animation& animation);
};