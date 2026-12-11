#include "Animation.h"

#include <cmath>
#include <iostream>

engine::Animation::Animation() :
	name("NULL"),
	currentFrame(0),
	currentTime(0.0f),
	frameLength(1.0f),
	animLength(1.0f),
	speed(1.0f),
	referenceHeight(0.0f),
	hasCustomReferenceHeight(false)
{
}

engine::Animation::Animation(float length, std::string name) :
	name(name),
	currentFrame(0),
	currentTime(0.0f),
	frameLength(length),
	animLength(length),
	speed(1.0f),
	referenceHeight(0.0f),
	hasCustomReferenceHeight(false)
{
}

engine::Animation::~Animation(void) {}

void engine::Animation::SetName(std::string newName)
{
	name = newName;
}

void engine::Animation::SetLength(float length)
{
	if (length <= 0.0f)
	{
		std::cout << "Animation length must be positive!" << std::endl;
		return;
	}

	animLength = length;
	UpdateFrameLength();
}

void engine::Animation::SetSpeed(float speed)
{
	if (speed <= 0.0f)
	{
		std::cout << "Animation speed must be positive!" << std::endl;
		return;
	}

	this->speed = speed;
	UpdateFrameLength();
}

void engine::Animation::SetReferenceHeight(float height)
{
	if (height <= 0.0f)
	{
		hasCustomReferenceHeight = false;
		referenceHeight = 0.0f;
		for (const Frame& frame : frames)
		{
			if (frame.size.y > referenceHeight)
			{
				referenceHeight = frame.size.y;
			}
		}
		return;
	}

	referenceHeight = height;
	hasCustomReferenceHeight = true;
}

void engine::Animation::UpdateFrameLength()
{
	if (frames.empty() || animLength <= 0.0f || speed <= 0.0f)
	{
		frameLength = 0.0f;
		return;
	}

	frameLength = (animLength / speed) / static_cast<float>(frames.size());
}

void engine::Animation::Update()
{
	if (frames.empty() || animLength <= 0.0f || speed <= 0.0f || frameLength <= 0.0f)
	{
		currentFrame = 0;
		return;
	}

	const float totalDuration = animLength / speed;
	currentTime += static_cast<float>(Time::GetDeltaTime());

	if (currentTime >= totalDuration)
	{
		currentTime = std::fmod(currentTime, totalDuration);
	}

	int frameIndex = static_cast<int>(currentTime / frameLength);
	const int maxIndex = static_cast<int>(frames.size()) - 1;

	if (frameIndex < 0) frameIndex = 0;
	if (frameIndex > maxIndex) frameIndex = maxIndex;

	currentFrame = frameIndex;
}

void engine::Animation::AddFrame(math::Rect rect, math::Vector2 textureSize)
{
	if (textureSize.x <= 0.0f || textureSize.y <= 0.0f)
	{
		std::cout << "Texture size must be positive!" << std::endl;
		return;
	}

	if (rect.size.x <= 0.0f || rect.size.y <= 0.0f)
	{
		std::cout << "Frame rect size must be positive!" << std::endl;
		return;
	}

	Frame frame;

	math::Vector2 texMin = { 0.0f, 0.0f };
	math::Vector2 texMax = { textureSize.x, textureSize.y };
	math::Vector2 uvMin = { 0.0f, 1.0f };
	math::Vector2 uvMax = { 1.0f, 0.0f };

	math::Vector2 rectMax = { rect.pos.x + rect.size.x, rect.pos.y + rect.size.y };

	math::Vector2 topLeft = math::Vector2::Remap(rect.pos, texMin, texMax, uvMin, uvMax);
	math::Vector2 bottomRight = math::Vector2::Remap(rectMax, texMin, texMax, uvMin, uvMax);

	frame.uvCoords[0].u = topLeft.x;
	frame.uvCoords[0].v = bottomRight.y;

	frame.uvCoords[1].u = topLeft.x;
	frame.uvCoords[1].v = topLeft.y;

	frame.uvCoords[2].u = bottomRight.x;
	frame.uvCoords[2].v = topLeft.y;

	frame.uvCoords[3].u = bottomRight.x;
	frame.uvCoords[3].v = bottomRight.y;

	frame.size = rect.size;

	frames.push_back(frame);

	if (!hasCustomReferenceHeight && rect.size.y > referenceHeight)
	{
		referenceHeight = rect.size.y;
	}

	UpdateFrameLength();

	if (frameLength <= 0.0f)
	{
		std::cout << "Animation length can't be negative!" << std::endl;
	}
}

void engine::Animation::AddFrames(math::Rect rect, math::Vector2 textureSize, int framesAmount)
{
	if (framesAmount <= 0)
	{
		std::cout << "Cant load null frames!" << std::endl;
		return;
	}

	if (textureSize.x <= 0.0f || textureSize.y <= 0.0f)
	{
		std::cout << "Texture size must be positive!" << std::endl;
		return;
	}

	if (rect.size.x <= 0.0f || rect.size.y <= 0.0f)
	{
		std::cout << "Frame rect size must be positive!" << std::endl;
		return;
	}

	if (framesAmount == 1) return AddFrame(rect, textureSize);

	math::Rect frameRect = rect;
	frameRect.size.x = rect.size.x / static_cast<float>(framesAmount);

	for (int i = 0; i < framesAmount; i++)
	{
		frameRect.pos.x = rect.pos.x + frameRect.size.x * static_cast<float>(i);
		AddFrame(frameRect, textureSize);
	}

	return;
}

void engine::Animation::AddFrames(math::Rect rect, math::Vector2 textureSize, math::Vector2 framesAmount)
{
	const int cols = static_cast<int>(framesAmount.x);
	const int rows = static_cast<int>(framesAmount.y);

	if (cols <= 0 || rows <= 0)
	{
		std::cout << "Cant load null frames!" << std::endl;
		return;
	}

	if (textureSize.x <= 0.0f || textureSize.y <= 0.0f)
	{
		std::cout << "Texture size must be positive!" << std::endl;
		return;
	}

	if (rect.size.x <= 0.0f || rect.size.y <= 0.0f)
	{
		std::cout << "Frame rect size must be positive!" << std::endl;
		return;
	}

	if (cols == 1 && rows == 1) return AddFrame(rect, textureSize);

	math::Rect rowRect = rect;
	rowRect.size.y = rect.size.y / static_cast<float>(rows);

	for (int i = 0; i < rows; i++)
	{
		rowRect.pos.y = rect.pos.y + rowRect.size.y * static_cast<float>(i);
		AddFrames(rowRect, textureSize, cols);
	}

	return;
}

std::vector<engine::Frame>& engine::Animation::GetFrames()
{
	return frames;
}

const std::vector<engine::Frame>& engine::Animation::GetFrames() const
{
	return frames;
}

int engine::Animation::CurrentFrame() const
{
	return currentFrame;
}

float engine::Animation::GetReferenceHeight() const
{
	return referenceHeight;
}