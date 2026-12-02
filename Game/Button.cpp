#include "Button.h"

#include "CollisionManager.h"

Button::Button()
{
}

Button::~Button()
{

}

void Button::Start()
{
	Sprite::Start();

	currentState = State::Nothing;
	previousState = currentState;

	UpdateBounds();
}


void Button::Update()
{
	Sprite::Update();

	bool isMouseOver = engine::CollisionManager::Get()->IsPointInEntity(*this,input->GetMouseWorldPosition());
	bool isClicking = input->IsMouseButtonPressed(engine::MouseCode::ButtonLeft);

	switch (currentState)
	{
	case Button::State::Nothing:
	{
		if (isMouseOver) ChangeState(State::Hovered);

		break;
	}
	case Button::State::Hovered:
	{
		if (!isMouseOver)
		{
			ChangeState(State::Nothing);
			break;
		}

		if (isClicking)
		{
			ChangeState(State::Clicked);
		}

		break;
	}
	case Button::State::Clicked:
	{
		if (!isMouseOver)
		{
			ChangeState(State::Nothing);
			break;
		}

		if (!isClicking)
		{
			ChangeState(State::Hovered);
			if (onClick) onClick();
		}

		break;
	}
	default:
	{

		break;
	}
	}

	previousState = currentState;
}

void Button::SetupTextures(engine::Texture& normalTexture, engine::Texture& hoverTexture, engine::Texture& clickTexture)
{
	this->normalTexture = &normalTexture;
		this->hoverTexture = &hoverTexture;
		this->clickTexture = &clickTexture;

	SetTexture(normalTexture);
}

void Button::ChangeState(State newState)
{
	if (currentState == newState) return;

	currentState = newState;

	switch (newState)
	{
	case Button::State::Nothing:
		SetTexture(*normalTexture);
		break;
	case Button::State::Hovered:
		SetTexture(*hoverTexture);
		break;
	case Button::State::Clicked:
		SetTexture(*clickTexture);
		break;
	default:
		break;
	}

	UpdateBounds();
}