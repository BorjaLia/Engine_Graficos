#include "Shape.h"
#include "ResourceManager.h"

#include <math.h>

engine::Shape::Shape()
{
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