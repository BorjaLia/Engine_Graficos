#pragma once

#include "Core.h"

#include <string>
#include <unordered_map>

namespace engine
{
	/// The class that manages the resources
	///
	/// has a dictionary for each resource
	/// @ingroup Resources

	class Texture;
	class Shader;
	class Material;

	class ENGINE_API ResourceManager
	{
	private:
		ResourceManager() {}

		static ResourceManager* instance;

		std::unordered_map<std::string, Texture*> textures;
		std::unordered_map<std::string, Shader*> shaders;
		std::unordered_map<std::string, Material*> materials;

		Texture* noTexture = nullptr;
		Shader* defaultTextureShader = nullptr;
		Material* defaultTextureMaterial = nullptr;

	public:
		ResourceManager(const ResourceManager&) = delete;
		void operator=(const ResourceManager&) = delete;

		static ResourceManager* Get();

		void Initialize();
		void Clear();
		void Shutdown();

		Texture& GetTexture(const std::string& path);
		Shader& GetShader(const std::string& vertexPath, const std::string& fragmentPath);

		Material& GetMaterial(const std::string& vertexPath, const std::string& fragmentPath);
		Material& GetMaterial(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath);

		Texture& GetNoTexture();
		Material& GetDefaultTextureMaterial();
	};
}