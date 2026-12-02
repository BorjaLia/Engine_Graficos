#include "ChozoStatue.h"

void ChozoStatue::Start()
{
	SetAnimation(animations[0]);
}

void ChozoStatue::AddAnimation(const engine::Animation& animation)
{
	animations.push_back(animation);
}