#pragma once
#include "Sprite.h"

class Samus : public engine::Sprite
{
private:
	const float SPEED = 50;


public:
	void Update() override;
};