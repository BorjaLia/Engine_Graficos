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
		Animation(float length, std::string name = "NULL");
		~Animation();

		void SetName(std::string newName);
		void SetLength(float lenght);
		void SetSpeed(float speed);

		void Update();

		void AddFrame(math::Rect rect, math::Vector2 textureSize);
		void AddFrames(math::Rect rect, math::Vector2 textureSize, int framesAmount);
		void AddFrames(math::Rect rect, math::Vector2 textureSize, math::Vector2 framesAmount);

		int CurrentFrame();

		std::vector<Frame>& GetFrames();

	private:

		std::string name;

		float currentFrame;

		float currentTime;

		float frameLength;
		float animLength;

		float speed;

		std::vector<Frame> frames;
	};
}