#include "Shape.h"
#include "ResourceManager.h"

#include <math.h>

engine::Shape::Shape()
{

}

engine::Shape::~Shape()
{

}

void engine::Shape::AddVertex(math::Vertex v)
{
	engine::Entity2D::AddVertex(v);
}

void engine::Shape::Initialize()
{
	SetMaterial(engine::ResourceManager::Get()->GetMaterial("res/shaders/VertexShaderFlat.shader", "res/shaders/FragmentShaderFlat.shader"));

	Entity2D::Initialize();
}