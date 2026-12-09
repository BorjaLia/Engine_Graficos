#pragma once
#include "Shape.h"

#include "Core.h"

namespace engine
{
	class ENGINE_API Triangle : public Shape
	{
	public:
		
		Triangle();
		~Triangle();

		virtual void Initialize() override;
	};
}