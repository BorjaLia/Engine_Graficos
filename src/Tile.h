#pragma once
#include "Sprite.h"

namespace engine
{
	class ENGINE_API Tile : public Sprite
	{
	public:

		Tile();
		~Tile();

		bool HasCollision() { return hasCollision; };
		void SetCollision(bool collision) { hasCollision = collision; };

		unsigned int GetId();
		void SetId(unsigned int id);

	private:

		friend class TileMap;

		static void* operator new(std::size_t size)
		{
			void* ptr = ::operator new(size);
			return ptr;
		}

		static void* operator new[](std::size_t size)
		{
			void* ptr = ::operator new[](size);
			return ptr;
		}

		unsigned int id;
		bool hasCollision;
	};

}