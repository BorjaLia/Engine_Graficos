#pragma once
#include "Entity2D.h"

#include "Core.h"

namespace engine
{
	class ENGINE_API Shape : public Entity2D
	{
	public:

		Shape();
		~Shape();

		virtual void Initialize() override;
	};
}