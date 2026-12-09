#pragma once
#include "Shape.h"

#include "Core.h"

namespace engine
{
	class ENGINE_API RegularPolygon : public Shape
	{

	private:

		int sides;

	public:

		RegularPolygon(int sides);
		~RegularPolygon();

		virtual void Initialize() override;
	};
}