#include "Enemy.h"

#include <random>

Enemy::Enemy()
{

}

Enemy::~Enemy()
{

}

void Enemy::Initialize()
{
	SetTankColor(Tank::TankColor::White);
	SetTag("Enemy");

	moveSpeed = 10.0f;

	Tank::Initialize();
}

void Enemy::OnTrigger(engine::Entity2D* other)
{
	if (other->CompareTag("PlayerBullet"))
	{
		std::cout << "Enemy has been hit!" << std::endl;
		SetPosition(math::Vector2(10000000.0f, 10000000.0f));
	}
}

void Enemy::CaptureInputs()
{
	shotQueued = true;
	
	currentMoveTime += engine::Time::GetDeltaTime();

	if (currentMoveTime > maxMoveTime * 2.0f) currentMoveTime = 0.0f;

	if (currentMoveTime < maxMoveTime)
	{
		dir = math::Vector3::zero();
		return;
	}

	if (dir == math::Vector3::zero())
	{
		maxMoveTime = ((rand() % 100) / 100.0f) + 0.75f;
		maxShootingCooldown = ((rand() % 100) / 100.0f) + 1.5f;

		int value = (rand() % 2 == 1) ? 1 : -1;
	
		if (rand() % 2 == 1)
		{
			dir.x = value;
		}
		else
		{
			dir.y = value;
		}

		dir.normalize();
	}

	Tank::CaptureInputs();
}
