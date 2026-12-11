#pragma once

#include "Sprite.h"
#include "Bullet.h"

class Tank : public engine::Sprite
{
public:

	enum class TankColor
	{
		Yellow,
		Green,
		White,
		Magenta
	};

	Tank();
	~Tank();

	void Initialize() override;
	void Start() override;
	void Update() override;

	void OnCollision(engine::Entity2D* other) override;
	void OnTrigger(engine::Entity2D* other) override;

	void AddAnimation(const engine::Animation& animation);

	void SetTankColor(TankColor color) { this->tankColor = color; }
	TankColor GetTankColor() { return tankColor; }

	void LoadBullets(std::vector<Bullet*> bullets);

	const math::Vector2 GetDir() const { return dir; };

protected:

	TankColor tankColor = TankColor::Yellow;

	virtual void CaptureInputs();

	void Move();

	void Shoot();
	
	void UpdateCurrentAnimation();

	void ResolveHardCollision(engine::Entity2D* other);

	Bullet* GetNextBullet();

	bool isMoving = false;
	bool wasMoving = false;

	float moveSpeed = 25.0f;

	bool shotQueued = false;
	float maxShootingCooldown = 1.0f;
	float currentShootingCooldown = 0.0f;

	math::Vector3 dir;
	math::Vector3 lastDir;

	math::Vector3 lookingDir = math::Vector3(0.0f,1.0f,0.0f);

	std::vector<engine::Animation> animations;

	std::vector<Bullet*> bullets;
};
