#pragma once
#include "Sprite.h"

class ChozoStatue : public engine::Sprite
{
private:
	bool wasColliding = false;
	bool isColliding = false;

	std::vector<engine::Animation> animations;

	int timesTriggered = 0;
	void TriggerStatue();

public:
	void Start() override;
	void Update() override;

	void OnCollision(Entity2D* other) override;

	void AddAnimation(const engine::Animation& animation);
};