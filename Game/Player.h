#pragma once

#include "Tank.h"

class Player : public Tank
{
public:

	Player();
	~Player();

	void Initialize() override;
	void Update() override;

protected:

	void CaptureInputs() override;
};
