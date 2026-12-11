#pragma once

#include "Sprite.h"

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

	void AddAnimation(const engine::Animation& animation);

	void SetTankColor(TankColor color) { this->tankColor = color; }
	TankColor GetTankColor() { return tankColor; }

	const math::Vector2 GetDir() const { return dir; };

protected:

	TankColor tankColor = TankColor::Yellow;

	virtual void CaptureInputs();

	void Move();

	void UpdateCurrentAnimation();

	void ResolveWallCollision(engine::Entity2D* wall);

	bool isMoving = false;
	bool wasMoving = false;

	float moveSpeed = 25.0f;

	bool shotQueued = false;

	math::Vector3 dir;
	math::Vector3 lastDir;

	std::vector<engine::Animation> animations;
};
