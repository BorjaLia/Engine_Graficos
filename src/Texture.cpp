#include "Texture.h"

#include "stb/stb_image.h"

engine::Texture::Texture(const std::string path) : filePath(path), localBuffer(nullptr), size(math::Vector2(0.0f, 0.0f)), BPP(0)
{
	stbi_set_flip_vertically_on_load(1);
	int tempX = 0, tempY = 0;

	std::cout << "Looking at path: " << path;

	localBuffer = stbi_load(path.c_str(), &tempX, &tempY, &BPP, 4);

	if (!localBuffer)
	{
		std::cout << "\n No image loaded! Reason: " << stbi_failure_reason() << "\n";
	}

	size = math::Vector2(tempX, tempY);

	glGenTextures(1, &rendererId);
	glBindTexture(GL_TEXTURE_2D, rendererId);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, size.x, size.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, localBuffer);
	glBindTexture(GL_TEXTURE_2D, 0);

	if (localBuffer)
	{
		stbi_image_free(localBuffer);
	}
}

engine::Texture::~Texture()
{

}

engine::Texture& engine::Texture::NoTexture()
{
	static Texture noTexture;
	return noTexture;
}

engine::Texture::Texture() : filePath("NoTexture"), localBuffer(nullptr), size(math::Vector2(2.0f, 2.0f)), BPP(4)
{
	const unsigned char pixels[] =
	{
		255,   0, 255, 255,     0,   0,   0, 255,
		  0,   0,   0, 255,   255,   0, 255, 255
	};

	glGenTextures(1, &rendererId);
	glBindTexture(GL_TEXTURE_2D, rendererId);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 2, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
	glBindTexture(GL_TEXTURE_2D, 0);
}

engine::Texture::Texture(const std::string& path)
	: rendererId(0), filePath(path), localBuffer(nullptr), size(math::Vector2(0.0f, 0.0f)), BPP(0), isValid(false)
{
	stbi_set_flip_vertically_on_load(1);
	int tempX = 0, tempY = 0;

	std::cout << "Looking at path: " << path << "\n";

	localBuffer = stbi_load(path.c_str(), &tempX, &tempY, &BPP, 4);

	if (!localBuffer)
	{
		std::cout << "No image loaded! Reason: " << stbi_failure_reason() << "\n";
		return;
	}

	size = math::Vector2(static_cast<float>(tempX), static_cast<float>(tempY));

	glGenTextures(1, &rendererId);
	glBindTexture(GL_TEXTURE_2D, rendererId);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, tempX, tempY, 0, GL_RGBA, GL_UNSIGNED_BYTE, localBuffer);
	glBindTexture(GL_TEXTURE_2D, 0);

	stbi_image_free(localBuffer);
	localBuffer = nullptr;
	isValid = true;
}

engine::Texture::~Texture()
{
	if (rendererId != 0)
	{
		glDeleteTextures(1, &rendererId);
	}
}

void engine::Texture::Bind(unsigned int slot) const
{
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, rendererId);
}

void engine::Texture::Unbind()
{
	glBindTexture(GL_TEXTURE_2D, 0);
}