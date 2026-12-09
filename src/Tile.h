#pragma once
#include "Sprite.h"

namespace engine
{
	class ENGINE_API Tile : public Sprite
	{
	public:
		Tile();
		~Tile();
		bool isWalkable();
		void walkability(bool bWalkable);
		unsigned int getId();
		void setId(unsigned int id);

	private:
		unsigned int _id;
		bool _walkable;
	};

}