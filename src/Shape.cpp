#include "Shape.h"

#include "ResourceManager.h"

engine::Shape::Shape()
{
	Entity2D::Entity2D();
}

engine::Shape::~Shape()
{
}

void engine::Shape::Initialize()
{
	AddVertex(math::Vertex(math::Vector2(-0.1f, -0.1f), utils::Color::White()));
	AddVertex(math::Vertex(math::Vector2(-0.1f, 0.1f), utils::Color::White()));
	AddVertex(math::Vertex(math::Vector2(0.1f, 0.1f), utils::Color::White()));
	AddVertex(math::Vertex(math::Vector2(0.1f, -0.1f), utils::Color::White()));

	SetIndex({ 0,1,2,2,3,0 });

	SetMaterial(engine::ResourceManager::Get()->GetMaterial("res/shaders/VertexShaderFlat.shader", "res/shaders/FragmentShaderFlat.shader"));

	Entity2D::Initialize();
}

void engine::Shape::Start()
{
	Entity2D::Start();
}

void engine::Shape::Update()
{
	Entity2D::Update();
}

void engine::Shape::Draw()
{

	//if (material)
	//{
	//	material->SetTexture(&engine::ResourceManager::Get()->GetNoTexture());
	//}

	Entity2D::Draw();
}
