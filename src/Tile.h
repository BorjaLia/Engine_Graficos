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

		friend class TileMap;

		static void* operator new(std::size_t size)
		{
			return malloc(size);
		};

		static void* operator new[](std::size_t size)
		{ 
			return malloc(size);
		};

		unsigned int _id;
		bool _walkable;
	};

}