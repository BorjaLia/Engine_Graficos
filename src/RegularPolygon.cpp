#include "RegularPolygon.h"

#include "MathUtils.h"

engine::RegularPolygon::RegularPolygon(int sides)
{
	if (sides < 5)
	{
		std::cout << "Use dedicated Square or triangle class for less than 5 sides" << std::endl;
		this->sides = 5;
		return;
	}

	if (sides > 250)
	{
		std::cout << "Why would you need so many sides?" << std::endl;
		this->sides = 250;
		return;
	}

	this->sides = sides;
}

engine::RegularPolygon::~RegularPolygon()
{

}

void engine::RegularPolygon::Initialize()
{
	math::Vector2 currentPos = math::Vector2(1.0f,0.0f);

	float angleStep = 2.0f * math::PI / static_cast<float>(sides);

	for (int i = 0; i < sides; i++)
	{
		math::Vertex vertex = math::Vertex(currentPos.AsCartesianFromPolarRad(),GetTint());

		AddVertex(vertex);

		currentPos.y += angleStep;
	}

	for (int i = 1; i < sides - 1; i++)
	{
		AddIndex(0);
		AddIndex(i);
		AddIndex(i + 1);
	}

	engine::Shape::Initialize();
}