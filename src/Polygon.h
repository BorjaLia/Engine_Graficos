#pragma once
#include "Shape.h"

#include "Core.h"

namespace engine
{
	class ENGINE_API Polygon : public Shape
	{
	private:

		int points = 0;

	public:

		Polygon();
		~Polygon();

		void AddPoint(math::Vector2 point);

		virtual void Initialize() override;
	};
}