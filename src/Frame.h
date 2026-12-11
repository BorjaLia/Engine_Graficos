#pragma once

#include "Core.h"
#include "UVCoords.h"
#include "Vector2.h"

namespace engine
{
	/// The class that holds the coordinates and pixel dimensions of a frame in a texture atlas
	/// @ingroup Sprite
	class ENGINE_API Frame
	{
	public:
		Frame();
		~Frame();
		math::UVCoords uvCoords[4];
		math::Vector2 size = { 1.0f, 1.0f };
	};
}