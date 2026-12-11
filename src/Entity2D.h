#pragma once
#include "Entity.h"
#include "Bounds.h"

namespace engine
{
	enum class CollisionType
	{
		None,
		Solid,
		Trigger
	};

	class ENGINE_API Entity2D : public Entity
	{
	private:
	protected:

		void AddVertex(math::Vertex v);

		void AddIndex(int i);
		void SetIndex(std::vector<int> indices);

		std::vector<unsigned int> indices;
		std::vector<math::Vertex> vertices;

		unsigned int vbo;
		unsigned int ibo;
		unsigned int vao;

		glm::mat4 trs;
		Material* material;
		Bounds AABB;
		CollisionType collisionType;

		utils::Color tint;

	public:

		Entity2D();
		~Entity2D();

		void Initialize() override;

		void UpdateBufferData();

		void SetBounds(Bounds bounds) { AABB = bounds; }
		Bounds GetBounds() const { return AABB; }

		void SetPosition(math::Vector3 position) override;
		void SetRotation(math::Vector3 rotation) override;
		void SetScale(math::Vector3 scale) override;

		void SetMaterial(Material& material);
		Material* GetMaterial() const { return material; }

		utils::Color GetTint() { return tint; }
		virtual void SetTint(utils::Color tint);

		CollisionType GetCollisionType() const { return collisionType; }
		void SetCollisionType(CollisionType type) { collisionType = type; }

		virtual bool IsCompoundCollider() const { return false; }
		virtual void CheckSubCollisions(Entity2D* other) {}
		bool CanCollide() const { return IsCompoundCollider() || collisionType != CollisionType::None; }

		virtual void OnCollision(Entity2D* other);
		virtual void OnTrigger(Entity2D* other);

		void UpdateTransform();
		void UpdateBounds();

		virtual void Draw() override;


		// Inherited via Entity
		void Start() override;

		void Update() override;

	};
}