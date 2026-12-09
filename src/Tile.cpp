#include "Tile.h"

engine::Tile::Tile() {
	_id = 0;
	_walkable = false;
}
engine::Tile::~Tile() {
}
bool engine::Tile::isWalkable() {
	if (!_walkable)
		return false;

	else
		return true;
}
void engine::Tile::walkability(bool bWalkable) {
	_walkable = bWalkable;
}
unsigned int engine::Tile::getId() {
	return _id;
}
void engine::Tile::setId(unsigned int id) {
	_id = id;
}
