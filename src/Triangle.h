#pragma once
#include "Shape.h"

#include "Core.h"

namespace engine
{
	class ENGINE_API Triangle : public Shape
	{
	protected:

	public:
		
		Triangle();
		~Triangle();

		virtual void Initialize() override;
	};
}