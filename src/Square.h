#pragma once
#include "Shape.h"

#include "Core.h"

namespace engine
{
	class ENGINE_API Square : public Shape
	{
	protected:

	public:

		Square();
		~Square();

		virtual void Initialize() override;
	};
}