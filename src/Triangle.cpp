#include "Triangle.h"

engine::Triangle::Triangle()
{

}

engine::Triangle::~Triangle()
{

}

void engine::Triangle::Initialize()
{
	AddVertex(math::Vertex(math::Vector2(-1.0f, -1.0f), utils::Color::White()));
	AddVertex(math::Vertex(math::Vector2(0.0f, 1.0f), utils::Color::White()));
	AddVertex(math::Vertex(math::Vector2(1.0f, -1.0f), utils::Color::White()));

	SetIndex({ 0,1,2 });

	engine::Shape::Initialize();
}