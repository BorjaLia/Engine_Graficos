#include "MagentaFilter.h"

#include "Input.h"
#include "GameTime.h"
#include "ResourceManager.h"

MagentaFilter::MagentaFilter()
{
}

MagentaFilter::~MagentaFilter()
{
}

void MagentaFilter::Start()
{
	SetTint(color);
	engine::Shape::Start();
}

void MagentaFilter::Update()
{
	math::Vector3 dir = math::Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Up)) dir.y += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Left)) dir.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Down)) dir.y -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Right)) dir.x += 1.0f;

	this->SetPosition(this->GetPosition() + (dir * moveSpeed * engine::Time::GetDeltaTime()));

	engine:Shape::Update();
}
