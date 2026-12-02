#pragma once

#include "Shape.h"

#include "Color.h"

class MagentaFilter : public engine::Shape
{
public:
	MagentaFilter();
	~MagentaFilter();

	void Initialize() override;

	void Update() override;

private: 

	utils::Color color = utils::Color(1.0f,0.0f,1.0f,0.5f);

	float moveSpeed = 50.0f;
};
