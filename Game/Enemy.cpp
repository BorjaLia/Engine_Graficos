#include "Enemy.h"

Enemy::Enemy()
{
}

Enemy::~Enemy()
{
}

void Enemy::Start()
{
	engine::Sprite::Start();
}

void Enemy::Update()
{
	engine::Sprite::Update();
	this->SetPosition(this->GetPosition() + (dir * pushForce * engine::Time::GetDeltaTime()));
	
	dir = math::Vector3::zero();
}

void Enemy::OnCollision(engine::Entity2D* other)
{
	if (!other) return;

	if (other->CompareTag("Wall") || other->CompareTag("Tile"))
	{
		ResolveWallCollision(other);
		return;
	}

	if (other->CompareTag("Player"))
	{
		math::Vector2 newDir(this->GetPosition() - other->GetPosition());
		this->dir += math::Vector3(newDir.x, newDir.y, 0.0f);
	}
}

void Enemy::ResolveWallCollision(engine::Entity2D* wall)
{
	math::Vector3 myPos = this->GetPosition();
	engine::Bounds myBounds = this->GetBounds();

	math::Vector3 wallPos = wall->GetPosition();
	engine::Bounds wallBounds = wall->GetBounds();

	float myMinX = myPos.x + myBounds.min.x;
	float myMaxX = myPos.x + myBounds.max.x;
	float myMinY = myPos.y + myBounds.min.y;
	float myMaxY = myPos.y + myBounds.max.y;

	float wallMinX = wallPos.x + wallBounds.min.x;
	float wallMaxX = wallPos.x + wallBounds.max.x;
	float wallMinY = wallPos.y + wallBounds.min.y;
	float wallMaxY = wallPos.y + wallBounds.max.y;

	float overlapLeft = myMaxX - wallMinX;
	float overlapRight = wallMaxX - myMinX;
	float overlapDown = myMaxY - wallMinY;
	float overlapUp = wallMaxY - myMinY;

	if (overlapLeft <= 0.0f || overlapRight <= 0.0f || overlapDown <= 0.0f || overlapUp <= 0.0f)
	{
		return;
	}

	float minOverlapX = (overlapLeft < overlapRight) ? overlapLeft : overlapRight;
	float minOverlapY = (overlapDown < overlapUp) ? overlapDown : overlapUp;

	if (minOverlapX < minOverlapY)
	{
		if (overlapLeft < overlapRight)
		{
			myPos.x -= overlapLeft;
			if (dir.x > 0.0f) dir.x = 0.0f;
		}
		else
		{
			myPos.x += overlapRight;
			if (dir.x < 0.0f) dir.x = 0.0f;
		}
	}
	else
	{
		if (overlapDown < overlapUp)
		{
			myPos.y -= overlapDown;
			if (dir.y > 0.0f) dir.y = 0.0f;
		}
		else
		{
			myPos.y += overlapUp;
			if (dir.y < 0.0f) dir.y = 0.0f;
		}
	}

	this->SetPosition(myPos);
}