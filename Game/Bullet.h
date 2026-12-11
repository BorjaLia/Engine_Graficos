#pragma once

#include "Sprite.h"

class Bullet : public engine::Sprite
{
public:

	Bullet();
	~Bullet();

	void Initialize() override;
	void Update() override;

	void AddAnimation(const engine::Animation& animation);

	void OnTrigger(engine::Entity2D* other) override;

	const math::Vector2 GetDir() const { return dir; };

	void Shoot(math::Vector2 pos, math::Vector2 dir);

protected:

	void Move();

	void Disable();

	float moveSpeed = 35.0f;

	bool isActive = false;

	float currentLifetime = 0.0f;
	float maxLifetime = 3.0f;

	std::vector<engine::Animation> animations;

	math::Vector3 dir = math::Vector3::zero();

	friend class Tank;

	static void* operator new(std::size_t size)
	{
		return ::operator new(size);
	}

	static void operator delete(void* ptr) noexcept
	{
		::operator delete(ptr);
	}
};
