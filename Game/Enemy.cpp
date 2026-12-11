#include "Enemy.h"

Enemy::Enemy()
{

}

Enemy::~Enemy()
{

}

void Enemy::Initialize()
{
	SetTankColor(Tank::TankColor::White);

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
