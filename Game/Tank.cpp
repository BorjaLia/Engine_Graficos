#include "Tank.h"

#include "Input.h"
#include "SceneManager.h"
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
}

void Tank::Update()
{
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Escape))
	{
		engine::SceneManager::Get()->LoadScene(0);
	}

	engine::Sprite::Update();

	CaptureInputs();

	Move();

	UpdateCurrentAnimation();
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

void Tank::AddAnimation(const engine::Animation& animation)
{
	animations.push_back(animation);
}

void Tank::UpdateCurrentAnimation()
{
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

	if (!isMoving && wasMoving) animation.SetSpeed(1.0f);
	if (isMoving && !wasMoving) animation.SetSpeed(0.0f);
}

void Tank::CaptureInputs()
{
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Space) ||
		engine::Input::Get()->IsMouseButtonPressed(engine::MouseCode::ButtonLeft))
	{
		shotQueued = true;
	}
	
	dir = math::Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::W)) dir.y += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::S)) dir.y -= 1.0f;

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::D)) dir.x += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::A)) dir.x -= 1.0f;

	if (dir.x != 0 && dir.y != 0) dir.y = 0;
	
	wasMoving = isMoving;
	isMoving = (dir != math::Vector3::zero());
}

void Tank::Move()
{
	this->SetPosition(this->GetPosition() + (dir * moveSpeed * engine::Time::GetDeltaTime()));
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