#pragma once
#include "Sprite.h"

class ChozoStatue : public engine::Sprite
{
private:
	std::vector<engine::Animation> animations;

public:
	void Start() override;

	void AddAnimation(const engine::Animation& animation);
};