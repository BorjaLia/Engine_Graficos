#pragma once

#include "Tank.h"

class Enemy : public Tank
{
public:
	Enemy();
	~Enemy();

	void Initialize() override;

	void OnTrigger(engine::Entity2D* other);
};
