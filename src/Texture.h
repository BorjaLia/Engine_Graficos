#pragma once

#include "Renderer.h"
#include "Vector2.h"

#include <string>

namespace engine
{
	class ENGINE_API Texture
	{
	public:
		Texture(const std::string path);
		~Texture();

		static Texture& NoTexture();

		void Bind(unsigned int slot = 0) const;
		void Unbind();

		inline math::Vector2 GetSize() const { return size; };

	private:
		Texture();

		unsigned int rendererId;
		std::string filePath = "";

		unsigned char* localBuffer;
		math::Vector2 size;
		int BPP;
	};
}