#pragma once

#include "Square.h"

#include "Color.h"

class MagentaFilter : public engine::Square
{
public:
	MagentaFilter();
	~MagentaFilter();

	void Start() override;
	void Update() override;

private: 

	utils::Color color = utils::Color(1.0f,0.0f,1.0f,0.5f);

	float moveSpeed = 50.0f;
};
