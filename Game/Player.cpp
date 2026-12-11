#include "Player.h"

#include "Input.h"
#include "SceneManager.h"

Player::Player()
{
}

Player::~Player()
{
}

void Player::Initialize()
{
	Tank::Initialize();

	SetTag("Player");
}

void Player::Update()
{
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Escape))
	{
		engine::SceneManager::Get()->LoadScene(0);
	}
	Tank::Update();
}

void Player::OnTrigger(engine::Entity2D* other)
{
	if (other->CompareTag("EnemyBullet"))
	{
		std::cout << "Player has been hit!" << std::endl;
	}
}

void Player::CaptureInputs()
{
	if ((engine::Input::Get()->IsKeyPressed(engine::KeyCode::Space) ||
		engine::Input::Get()->IsMouseButtonPressed(engine::MouseCode::ButtonLeft)))
	{
		if(currentShootingCooldown < 0.1f) shotQueued = true;
	}

	dir = math::Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::W)) dir.y += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::S)) dir.y -= 1.0f;

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::D)) dir.x += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::A)) dir.x -= 1.0f;

	Tank::CaptureInputs();
}