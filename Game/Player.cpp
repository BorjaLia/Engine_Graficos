#include "Player.h"

#include "Input.h"
#include "Window.h"
#include "SceneManager.h"
#include "GameTime.h"
#include "Shader.h"

#include "Vector3.h"

#include "File.h"

#include <iostream>

Player::Player()
{
	dir = { 0.0f,0.0f,0.0f };
	animations.clear();
}

Player::~Player()
{

}

void Player::Start()
{
	engine::Sprite::Start();

	if (animations.size() == 0)
	{
		std::cout << "No animations have been set for the player!" << std::endl;
		return;
	}

	SetAnimation(animations[0]);
}

void Player::Update()
{
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Escape))
	{
		engine::SceneManager::Get()->LoadScene(0);
	}

	engine::Sprite::Update();

	wasRunning = isRunning;

	wasMoving = isMoving;
	isMoving = false;

	Teleport();
	
	GetInputs();

	Move();

	UpdateAnimation();
}

void Player::OnCollision(engine::Entity2D* other)
{
	std::cout << "Player collided with something" << std::endl;

	math::Vector2 newDir(this->GetPosition() - other->GetPosition());
	this->dir = newDir;
}

void Player::AddAnimation(const engine::Animation& animation)
{
	animations.push_back(animation);
}

void Player::Teleport()
{
	queueTeleport = engine::Input::Get()->IsMouseButtonPressed(engine::MouseCode::Button0);

	if (queueTeleport && !isTeleporting)
	{
		math::Vector2 mouseWorldPos = engine::Input::Get()->GetMouseWorldPosition();

		this->SetPosition(mouseWorldPos);

		std::cout << "\n" << "Mouse World: " << mouseWorldPos.ToString() << std::endl;
	}

	isTeleporting = queueTeleport;
}

void Player::UpdateAnimation()
{

	if (isRunning && !wasRunning)
	{
		animation.SetSpeed(runMultiplier);
	}
	else if (!isRunning && !wasRunning)
	{
		animation.SetSpeed(1.0f);
	}

	isMoving = (dir != math::Vector3::zero());

	if (isMoving && !wasMoving)
	{
		SetAnimation(animations[1]);
	}
	else if (!isMoving && wasMoving)
	{
		SetAnimation(animations[0]);
	}

	if (dir.x != 0.0f)
	{
		SetFlipX(dir.x < 0.0f);
	}
}

void Player::GetInputs()
{
	dir = math::Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::W)) dir.y += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::A)) dir.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::S)) dir.y -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::D)) dir.x += 1.0f;

	isRunning = engine::Input::Get()->IsKeyPressed(engine::KeyCode::LeftShift);
}

void Player::Move()
{
	this->SetPosition(this->GetPosition() + (dir * walkSpeed * (isRunning ? runMultiplier : 1.0f) * engine::Time::GetDeltaTime()));
}

void Player::ShowPosition()
{
	std::cout << "Position: " << this->GetPosition().ToString() << std::endl;
}