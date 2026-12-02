#pragma once
#include "Sprite.h"

class Samus : public engine::Sprite
{
private:
	const float SPEED = 50;

	bool wasMoving = false;
	std::vector<engine::Animation> animations;

public:
	void Start() override;
	void Update() override;

	void AddAnimation(const engine::Animation& animation);
};