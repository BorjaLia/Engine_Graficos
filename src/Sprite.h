#pragma once

#include "Entity2D.h"
#include "Core.h"
#include "Animation.h"
#include "Texture.h"
#include "UVCoords.h"

namespace engine
{
	class ENGINE_API Sprite : public Entity2D
	{
	protected:

		Animation animation;

		int currentFrame = 0;
		int previousFrame = -1;

		void SetAnimation(const Animation& animation);
		void ClearAnimation();

	public:
		Sprite();
		~Sprite(void);

		void SetTextureCoordinates(float u0, float v0,
			float u1, float v1,
			float u2, float v2,
			float u3, float v3);

		void SetTextureCoordinates(math::UVCoords uv1, math::UVCoords uv2, math::UVCoords uv3, math::UVCoords uv4);

		void SetTexture(Texture& texture);
		Texture& GetTexture() { return *texture; };

		void FlipX() { isFlippedX = !isFlippedX; }
		void FlipY() { isFlippedY = !isFlippedY; }

		void SetFlipX(bool flipped) { isFlippedX = flipped; }
		void SetFlipY(bool flipped) { isFlippedY = flipped; }

		bool GetFlipX() { return isFlippedX; }
		bool GetFlipY() { return isFlippedY; }

		void Start() override;
		void Update() override;
		void Draw() override;

	private:
		Texture* texture = nullptr;

		bool isFlippedX = false;
		bool isFlippedY = false;
	};
}