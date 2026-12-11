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
		void OnTrigger(Entity2D* other) override;

		bool HasCollision() const { return GetCollisionType() != CollisionType::None; }
		void SetCollision(bool collision) { SetCollisionType(collision ? CollisionType::Solid : CollisionType::None); }

		unsigned int GetId() const { return id; }
		void SetId(unsigned int id) { this->id = id; }

	private:

		void MarkColliding();

		utils::Color baseTint;
		bool isColliding;
		unsigned int id;

	protected:

		friend class TileMap;

		static void* operator new(std::size_t size)
		{
			return ::operator new(size);
		}

		static void operator delete(void* ptr) noexcept
		{
			::operator delete(ptr);
		}
	};
}
