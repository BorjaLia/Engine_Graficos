#include "Tile.h"

engine::Tile::Tile() 
{
	id = 0;
	hasCollision = true;
}

engine::Tile::~Tile() 
{
}

unsigned int engine::Tile::GetId() 
{
	return id;
}

void engine::Tile::SetId(unsigned int id) 
{
	this->id = id;
}
