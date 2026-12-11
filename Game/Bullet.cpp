#include "Bullet.h"

#include "ResourceManager.h"
#include "Animation.h"

Bullet::Bullet()
{
}

Bullet::~Bullet()
{
}

void Bullet::Initialize()
{
	engine::Sprite::Initialize();

	engine::Texture& texture = engine::ResourceManager::Get()->GetTexture("res/assets/BattleCityMapSprites.png");
	texture.SetFilter(engine::Texture::FilterType::Nearest);
	SetTexture(texture);

	{
		engine::Animation anim = engine::Animation(0.5f);
		anim.AddFrame(math::Rect(math::Vector2(67.0f, 102.0f), math::Vector2(3.0f, 4.0f)), texture.GetSize());
		AddAnimation(anim);
	}

	{
		engine::Animation anim = engine::Animation(0.5f);
		anim.AddFrame(math::Rect(math::Vector2(74.0f, 102.0f), math::Vector2(4.0f, 3.0f)), texture.GetSize());
		AddAnimation(anim);
	}

	{
		engine::Animation anim = engine::Animation(0.5f);
		anim.AddFrame(math::Rect(math::Vector2(83.0f, 102.0f), math::Vector2(3.0f, 4.0f)), texture.GetSize());
		AddAnimation(anim);
	}

	{
		engine::Animation anim = engine::Animation(0.5f);
		anim.AddFrame(math::Rect(math::Vector2(90.0f, 102.0f), math::Vector2(4.0f, 3.0f)), texture.GetSize());
		AddAnimation(anim);
	}

	if(GetTag() == "") SetTag("Bullet");

	Disable();
}

void Bullet::Update()
{
	if (!isActive) return;

	if (currentLifetime < maxLifetime)
	{
		currentLifetime += engine::Time::GetDeltaTime();
		if (currentLifetime > maxLifetime)
		{
			Disable();
			return;
		}
	}

	Sprite::Update();

	Move();
}

void Bullet::AddAnimation(const engine::Animation& animation)
{
	animations.push_back(animation);
}

void Bullet::OnTrigger(engine::Entity2D* other)
{
	if (other->CompareTag("BreakableWall") || 
		(other->CompareTag("Enemy") && CompareTag("PlayerBullet")) ||
		(other->CompareTag("Player") && CompareTag("EnemyBullet")) ||
		other->CompareTag("Wall"))
	{
		Disable();
	}
}

void Bullet::Shoot(math::Vector2 pos, math::Vector2 dir)
{
	isActive = true;

	SetCollisionType(engine::CollisionType::Trigger);

	SetPosition(pos);
	SetBounds(GetScale());

	this->dir = dir;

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

void Bullet::Move()
{
	this->SetPosition(this->GetPosition() + (dir * moveSpeed * engine::Time::GetDeltaTime()));
}

void Bullet::Disable()
{
	isActive = false;

	currentLifetime = 0;
	SetCollisionType(engine::CollisionType::None);
	SetPosition(math::Vector2(10000000.0f, 10000000.0f));
	dir = math::Vector3::zero();
}