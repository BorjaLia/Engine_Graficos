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
