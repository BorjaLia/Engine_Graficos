#pragma once
#include "Entity.h"
#include "Bounds.h"

namespace engine
{
	class ENGINE_API Entity2D : public Entity
	{
	private:
	protected:

		virtual void AddVertex(math::Vertex v);

		std::vector<unsigned int> indices;
		std::vector<math::Vertex> vertices;

		unsigned int vbo;
		unsigned int ibo;
		unsigned int vao;

		glm::mat4 trs;
		Material* material;
		Bounds AABB;

		utils::Color tint;

	public:

		Entity2D();
		~Entity2D();

		void Initialize() override;

		void AddIndex(int i);
		void SetIndex(std::vector<int> indices);

		void UpdateBufferData();

		void SetBounds(Bounds bounds) { AABB = bounds; }
		Bounds GetBounds() const { return AABB; }

		void SetPosition(math::Vector3 position) override;
		void SetRotation(math::Vector3 rotation) override;
		void SetScale(math::Vector3 scale) override;

		void SetMaterial(Material& material);
		Material* GetMaterial() const { return material; }

		virtual void OnCollision(Entity2D* other);

		void UpdateTransform();
		void UpdateBounds();

		virtual void Draw() override;

		inline utils::Color GetTint() { return tint; }
		inline void SetTint(utils::Color tint) { this->tint = tint; }


		// Inherited via Entity
		void Start() override;

		void Update() override;

	};
}