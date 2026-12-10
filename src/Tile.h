#pragma once
#include "Sprite.h"

namespace engine
{
	class ENGINE_API Tile : public Sprite
	{
	public:

		Tile();
		~Tile();

		void Update() override;
		void SetTint(utils::Color tint) override;
		void OnCollision(Entity2D* other) override;


		bool HasCollision() { return hasCollision; };
		void SetCollision(bool collision) { hasCollision = collision; };

		unsigned int GetId();
		void SetId(unsigned int id);
	private:

		utils::Color baseTint;
		bool isColliding;

		unsigned int id;
		bool hasCollision;

	protected:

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

		static void operator delete(void* ptr) noexcept
		{
			::operator delete(ptr);
		}

		static void operator delete[](void* ptr) noexcept
		{
			::operator delete[](ptr);
		}

	};

}