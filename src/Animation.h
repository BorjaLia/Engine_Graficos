#pragma once

#include "Core.h"
#include "GameTime.h"
#include "Frame.h"
#include "Rect.h"

#include <vector>

namespace engine
{
	/// The class responsible of holding the frames of an animation
	/// @ingroup Sprite

	class ENGINE_API  Animation
	{
	public:
		Animation();
		Animation(float length, std::string name = "NULL");
		~Animation();

		void SetName(std::string newName);
		void SetLength(float length);
		void SetSpeed(float speed);
		float GetSpeed() { return speed; };
		void SetReferenceHeight(float height);

		void Update();

		void AddFrame(math::Rect rect, math::Vector2 textureSize);
		void AddFrames(math::Rect rect, math::Vector2 textureSize, int framesAmount);
		void AddFrames(math::Rect rect, math::Vector2 textureSize, math::Vector2 framesAmount);

		int CurrentFrame() const;
		float GetReferenceHeight() const;

		std::vector<Frame>& GetFrames();
		const std::vector<Frame>& GetFrames() const;

	private:

		void UpdateFrameLength();

		std::string name = "NULL";

		int currentFrame = 0;
		float currentTime = 0.0f;

		float frameLength = 0.0f;
		float animLength = 0.0f;

		float speed = 1.0f;
		float referenceHeight = 0.0f;
		bool hasCustomReferenceHeight = false;

		std::vector<Frame> frames;
	};
}