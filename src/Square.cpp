#include "Square.h"

engine::Square::Square()
{

}

engine::Square::~Square()
{

}

void engine::Square::Initialize()
{
	AddVertex(math::Vertex(math::Vector2(-1.0f, -1.0f), utils::Color::White()));
	AddVertex(math::Vertex(math::Vector2(-1.0f, 1.0f), utils::Color::White()));
	AddVertex(math::Vertex(math::Vector2(1.0f, 1.0f), utils::Color::White()));
	AddVertex(math::Vertex(math::Vector2(1.0f, -1.0f), utils::Color::White()));

	SetIndex({ 0,1,2,2,3,0 });

	engine::Shape::Initialize();
}