#pragma once

#include "Tank.h"

class Player : public Tank
{
public:

	Player(int controlScheme = 1);
	~Player();

	void Initialize() override;
	void Update() override;

	void OnTrigger(engine::Entity2D* other) override;

protected:

	void CaptureInputs() override;

	int controlScheme = 1;
	int health = 3;
};
