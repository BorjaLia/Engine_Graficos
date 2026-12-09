#include "Polygon.h"

engine::Polygon::Polygon()
{

}

engine::Polygon::~Polygon()
{

}

void engine::Polygon::AddPoint(math::Vector2 point)
{
	points++;

	math::Vertex vertex = math::Vertex(point, GetTint());

	AddVertex(vertex);
}

void engine::Polygon::Initialize()
{
	if (points < 3)
	{
		std::cout << "A polygon can't have less than 3 sides!" << std::endl;
		return;
	}

	for (int i = 1; i < points - 1; i++)
	{
		AddIndex(0);
		AddIndex(i);
		AddIndex(i + 1);
	}

	engine::Shape::Initialize();
}