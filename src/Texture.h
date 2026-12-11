#pragma once

#include "Renderer.h"
#include "Vector2.h"

#include <string>

namespace engine
{
	class ENGINE_API Texture
	{
	public:
		enum class FilterType
		{
			Nearest,
			Linear
		};

		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;

		void Bind(unsigned int slot = 0) const;
		void Unbind();

		void SetFilter(FilterType type);
		inline FilterType GetFilter() const { return filterType; }

		inline math::Vector2 GetSize() const { return size; };
		inline bool IsValid() const { return isValid; }

	private:
		friend class ResourceManager;

		Texture();
		Texture(const std::string& path);
		~Texture();

		unsigned int rendererId;
		std::string filePath = "";

		unsigned char* localBuffer;
		math::Vector2 size;
		int BPP;
		bool isValid = false;
		FilterType filterType = FilterType::Linear;
	};
}