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

void MagentaFilter::Initialize()
{
	AddVertex(math::Vertex(math::Vector2(-0.1f, -0.1f), color));
	AddVertex(math::Vertex(math::Vector2(-0.1f, 0.1f), color));
	AddVertex(math::Vertex(math::Vector2(0.1f, 0.1f), color));
	AddVertex(math::Vertex(math::Vector2(0.1f, -0.1f), color));

	SetIndex({ 0,1,2,2,3,0 });

	SetMaterial(engine::ResourceManager::Get()->GetMaterial("res/shaders/VertexShaderFlat.shader","res/shaders/FragmentShaderFlat.shader"));
	
	SetTint(color);

	Shape::Initialize();
}

void MagentaFilter::Update()
{
	math::Vector3 dir = math::Vector3::zero();

	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Up)) dir.y += 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Left)) dir.x -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Down)) dir.y -= 1.0f;
	if (engine::Input::Get()->IsKeyPressed(engine::KeyCode::Right)) dir.x += 1.0f;

	this->SetPosition(this->GetPosition() + (dir * moveSpeed * engine::Time::GetDeltaTime()));
}
