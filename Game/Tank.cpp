#include "Tank.h"

#include "ResourceManager.h"

Tank::Tank()
{
}

Tank::~Tank()
{
}

void Tank::Initialize()
{
	engine::Sprite::Initialize();

	engine::Texture& texture = engine::ResourceManager::Get()->GetTexture("res/assets/BattleCityTankSprites.png");
	texture.SetFilter(engine::Texture::FilterType::Nearest);
	SetTexture(texture);

	math::Vector2 startingPos = math::Vector2(0.0f, 0.0f);

	switch (tankColor)
	{
	case Tank::TankColor::Yellow:
		startingPos = math::Vector2(0.0f, 0.0f);
		break;
	case Tank::TankColor::Green:
		startingPos = math::Vector2(0.0f, 128.0f);
		break;
	case Tank::TankColor::White:
		startingPos = math::Vector2(128.0f, 0.0f);
		break;
	case Tank::TankColor::Magenta:
		startingPos = math::Vector2(128.0f, 128.0f);
		break;
	default:
		break;
	}

	for (int i = 0; i < 4; i++)
	{
		engine::Animation anim = engine::Animation(0.5f);
		anim.AddFrames(math::Rect(startingPos, math::Vector2(2 * 16.0f, 16.0f)), texture.GetSize(), 2);
		AddAnimation(anim);
		startingPos.x += 32.0f;
	}
}

void Tank::Start()
{
	engine::Sprite::Start();

	if (animations.size() == 0)
	{
		std::cout << "No animations have been set for this tank!" << std::endl;
		return;
	}

	SetAnimation(animations[0]);
	animation.SetSpeed(0.0f);
}

void Tank::Update()
{
	engine::Sprite::Update();

	lastDir = dir;

	if (dir != math::Vector3::zero()) lookingDir = dir;

	CaptureInputs();

	Move();

	Shoot();

	UpdateCurrentAnimation();

	UpdateBullets();
}

void Tank::Draw()
{
	DrawBullets();

	Sprite::Draw();
}

void Tank::OnCollision(engine::Entity2D* other)
{
	if (!other) return;

	if (other->CompareTag("Wall") || other->CompareTag("Tile"))
	{
		ResolveWallCollision(other);
		return;
	}
}

void Tank::OnTrigger(engine::Entity2D* other)
{
	if (other->CompareTag("Bullet"))
	{
		std::cout << "TANK HAS BEEN HIT!!!!!!!!!!!" << std::endl;
	}
}

void Tank::AddAnimation(const engine::Animation& animation)
{
	animations.push_back(animation);
}

void Tank::UpdateCurrentAnimation()
{
	if (!isMoving && wasMoving)
	{
		animation.SetSpeed(0.0f);
	}

	if (isMoving && !wasMoving)
	{
		animation.SetSpeed(1.0f);
	}

	if (!(dir != lastDir))return;

	if (dir.y > 0) // up
	{
		SetAnimation(animations[0]);
	}
	if (dir.y < 0) // down
	{
		SetAnimation(animations[2]);
	}
	if (dir.x < 0) // left
	{
		SetAnimation(animations[1]);
	}
	if (dir.x > 0) // right
	{
		SetAnimation(animations[3]);
	}
}

void Tank::UpdateBullets()
{
	for (Bullet& b : bullets)
	{
		b.Update();
	}
}

void Tank::DrawBullets()
{
	for (Bullet& b : bullets)
	{
		b.Draw();
	}
}

void Tank::CaptureInputs()
{
	if (dir.x != 0 && dir.y != 0) dir.y = 0;

	wasMoving = isMoving;
	isMoving = (dir != math::Vector3::zero());
}

void Tank::Move()
{
	this->SetPosition(this->GetPosition() + (dir * moveSpeed * engine::Time::GetDeltaTime()));
}

void Tank::Shoot()
{
	if (currentShootingCooldown > 0.0f)
	{
		currentShootingCooldown -= engine::Time::GetDeltaTime();
		if (currentShootingCooldown < 0.0f) currentShootingCooldown = 0.0f;
		return;
	}

	if (!shotQueued) return;

	currentShootingCooldown = maxShootingCooldown;
	shotQueued = false;

	Bullet& bullet = GetNextBullet();

	bullet.Shoot(GetPosition(), lookingDir);
}

void Tank::ResolveWallCollision(engine::Entity2D* wall)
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

Bullet& Tank::GetNextBullet()
{
	for (int i = 0; i < bullets.size(); i++)
	{
		if (!bullets[i].isActive) return bullets[i];
	}

	std::cout << "No inactive bullet, creating new" << std::endl;

	Bullet newBullet;
	newBullet.Initialize();
	bullets.push_back(newBullet);

	return bullets.back();
}
