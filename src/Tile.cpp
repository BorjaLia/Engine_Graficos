#include "Tile.h"

engine::Tile::Tile()
{
	baseTint = utils::Color::White();
	isColliding = false;
	id = 0;

	SetCollisionType(CollisionType::None);
	SetTag("Tile");
}

engine::Tile::~Tile()
{
}

void engine::Tile::Update()
{
	Sprite::Update();

	isColliding = false;
	Entity2D::SetTint(baseTint);
}

void engine::Tile::SetTint(utils::Color tint)
{
	baseTint = tint;
	if (!isColliding)
	{
		Entity2D::SetTint(tint);
	}
}

void engine::Tile::MarkColliding()
{
	isColliding = true;
	Entity2D::SetTint(utils::Color(1.0f, 0.0f, 0.0f, 0.5f));
}

void engine::Tile::OnCollision(Entity2D* other)
{
	MarkColliding();
}

void engine::Tile::OnTrigger(Entity2D* other)
{
	MarkColliding();
}
