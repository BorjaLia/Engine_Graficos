#pragma once
#include "Shape.h"

#include "Core.h"

namespace engine
{
	class ENGINE_API Polygon : public Shape
	{
	protected:

		int vertexAmount = 0;

	public:

		Polygon();
		~Polygon();

		virtual void Initialize() override;
	};
}