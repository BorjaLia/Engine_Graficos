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
