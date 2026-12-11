#include "Player.h"

#include "Input.h"
#include "SceneManager.h"

Player::Player(int controlScheme)
{
	this->controlScheme = controlScheme;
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
		health--;
		if (health == 0)
		{
			std::cout << "Player has died!" << std::endl;
			engine::SceneManager::Get()->LoadScene(0);
		}
	}
}

void Player::CaptureInputs()
{
	if ((engine::Input::Get()->IsKeyPressed((controlScheme == 1) ? engine::KeyCode::Space : engine::KeyCode::RightShift) ||
		engine::Input::Get()->IsMouseButtonPressed((controlScheme == 1) ? engine::MouseCode::ButtonLeft : engine::MouseCode::ButtonRight)))
	{
		if (currentShootingCooldown < 0.1f) shotQueued = true;
	}

	dir = math::Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed((controlScheme == 1) ? engine::KeyCode::W : engine::KeyCode::Up)) dir.y += 1.0f;
	if (engine::Input::Get()->IsKeyPressed((controlScheme == 1) ? engine::KeyCode::S : engine::KeyCode::Down)) dir.y -= 1.0f;

	if (engine::Input::Get()->IsKeyPressed((controlScheme == 1) ? engine::KeyCode::A : engine::KeyCode::Left)) dir.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed((controlScheme == 1) ? engine::KeyCode::D : engine::KeyCode::Right)) dir.x += 1.0f;

	Tank::CaptureInputs();
}