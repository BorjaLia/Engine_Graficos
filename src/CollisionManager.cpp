#include "CollisionManager.h"

engine::CollisionManager* engine::CollisionManager::instance = nullptr;

engine::CollisionManager* engine::CollisionManager::Get()
{
	if (instance == nullptr)
	{
		instance = new engine::CollisionManager();
	}
	return instance;
}

void engine::CollisionManager::Initialize(std::vector<engine::Entity*>* entities)
{

}

void engine::CollisionManager::Update()
{
	if (entities == nullptr || entities->size() < 2) return;

	for (size_t i = 0; i < entities->size() - 1; i++)
	{
		Entity2D& a = *(*entities)[i];
		if (!a.CanCollide()) continue;

		for (size_t j = i + 1; j < entities->size(); j++)
		{
			Entity2D& b = *(*entities)[j];
			if (!b.CanCollide()) continue;

			ResolvePair(a, b);
		}
	}
}

void engine::CollisionManager::ResolvePair(Entity2D& a, Entity2D& b)
{
	if (a.IsCompoundCollider() && b.IsCompoundCollider()) return;
	if (!IsCollidingEntity(a, b)) return;

	if (a.IsCompoundCollider())
	{
		a.CheckSubCollisions(&b);
		return;
	}

	if (b.IsCompoundCollider())
	{
		b.CheckSubCollisions(&a);
		return;
	}

	DispatchCollision(a, b);
}

void engine::CollisionManager::DispatchCollision(Entity2D& a, Entity2D& b)
{
	CollisionType typeA = a.GetCollisionType();
	CollisionType typeB = b.GetCollisionType();

	if (typeA == CollisionType::None || typeB == CollisionType::None) return;

	if (typeA == CollisionType::Trigger || typeB == CollisionType::Trigger)
	{
		a.OnTrigger(&b);
		b.OnTrigger(&a);
		return;
	}

	a.OnCollision(&b);
	b.OnCollision(&a);
}

void engine::CollisionManager::SetEntities(std::vector<Entity*>* entities)
{		
	this->entities->clear();

	for (Entity* e : *entities)
	{
		Entity2D* e2D = dynamic_cast<Entity2D*>(e);
		if (e2D != nullptr)
		{
			this->entities->push_back(e2D);
		}
	}
}

bool engine::CollisionManager::IsCollidingEntity(Entity2D& a, Entity2D& b)
{
	Bounds ab = a.GetBounds();
	Bounds bb = b.GetBounds();

	math::Vector3 posA = a.GetPosition();
	math::Vector3 posB = b.GetPosition();

	ab.min += posA;
	ab.max += posA;
	bb.min += posB;
	bb.max += posB;

	return IsCollidingAABB(ab, bb);
}

bool engine::CollisionManager::IsCollidingAABB(Bounds& a, Bounds& b)
{
	return
		a.max.x >= b.min.x && a.min.x <= b.max.x &&
		a.max.y >= b.min.y && a.min.y <= b.max.y &&
		a.max.z >= b.min.z && a.min.z <= b.max.z;
}

bool engine::CollisionManager::IsPointInEntity(Entity2D& entity, math::Vector2 point)
{
	math::Vector2& localPoint = point;

	localPoint.x -= entity.GetPosition().x;
	localPoint.y -= entity.GetPosition().y;

	return IsPointInAABB(entity.GetBounds(), point);
}


bool engine::CollisionManager::IsPointInAABB(Bounds bounds, math::Vector2 point)
{
	bool horizontal = (bounds.min.x <= point.x && bounds.max.x >= point.x);
	bool vertical = (bounds.min.y <= point.y && bounds.max.y >= point.y);

	return (horizontal && vertical);
}