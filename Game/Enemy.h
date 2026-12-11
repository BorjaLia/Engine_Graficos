#pragma once

#include "Tank.h"

class Enemy : public Tank
{
public:
	Enemy();
	~Enemy();

	void Initialize() override;

	void OnTrigger(engine::Entity2D* other);

private:
	void CaptureInputs() override;

	float currentMoveTime = 0.0f;
	float maxMoveTime = 1.0f;
};
