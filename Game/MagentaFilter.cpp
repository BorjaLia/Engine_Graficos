#include "MagentaFilter.h"
#include "ResourceManager.h"
#include <Input.h>
#include <GameTime.h>
using namespace math;

void MagentaFilter::Initialize()
{
	AddVertex(Vertex(Vector2(-1, 1), utils::Color(1, 0, 1, 0.5f)));
	AddVertex(Vertex(Vector2(1, 1), utils::Color(1, 0, 1, 0.5f)));
	AddVertex(Vertex(Vector2(1, -1), utils::Color(1, 0, 1, 0.5f)));
	AddVertex(Vertex(Vector2(-1, -1), utils::Color(1, 0, 1, 0.5f)));

	SetIndex({ 0, 3, 2, 2, 1, 0 });

	SetMaterial(engine::ResourceManager::Get()->GetMaterial("res/shaders/VertexShader.shader", "res/shaders/FragmentShader.shader"));

	Shape::Initialize();
}

void MagentaFilter::Update()
{
	Shape::Update();

	Vector3 dir = Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Up)) dir.y += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Left)) dir.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Down)) dir.y -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Right)) dir.x += 1.0f;

	this->SetPosition(this->GetPosition() + (dir * SPEED * engine::Time::GetDeltaTime()));
}
