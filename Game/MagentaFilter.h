#pragma once
#include <Shape.h>

class MagentaFilter : public engine::Shape
{
private:

	const float SPEED = 50;

public:
	void Initialize() override;
	void Update() override;
};