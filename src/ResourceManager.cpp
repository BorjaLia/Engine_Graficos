#include "ResourceManager.h"

#include "Texture.h"
#include "Shader.h"
#include "Material.h"

#include <iostream>

namespace engine
{
	ResourceManager* ResourceManager::instance = nullptr;

	ResourceManager* ResourceManager::Get()
	{
		if (!instance)
		{
			instance = new ResourceManager();
		}
		return instance;
	}

	void ResourceManager::Initialize()
	{
		GetNoTexture();
		GetDefaultTextureMaterial();
	}

	void ResourceManager::Clear()
	{
		for (auto& [key, material] : materials)
		{
			delete material;
		}
		materials.clear();

		for (auto& [key, shader] : shaders)
		{
			delete shader;
		}
		shaders.clear();

		for (auto& [key, texture] : textures)
		{
			delete texture;
		}
		textures.clear();
	}

	void ResourceManager::Shutdown()
	{
		Clear();

		delete defaultTextureMaterial;
		defaultTextureMaterial = nullptr;

		delete defaultTextureShader;
		defaultTextureShader = nullptr;

		delete noTexture;
		noTexture = nullptr;

		delete instance;
		instance = nullptr;
	}

	Texture& ResourceManager::GetTexture(const std::string& path)
	{
		auto it = textures.find(path);
		if (it != textures.end())
		{
			return *it->second;
		}

		Texture* texture = new Texture(path);
		if (!texture->IsValid())
		{
			delete texture;
			return GetNoTexture();
		}

		textures[path] = texture;
		return *texture;
	}

	Shader& ResourceManager::GetShader(const std::string& vertexPath, const std::string& fragmentPath)
	{
		const std::string key = vertexPath + "|" + fragmentPath;

		auto it = shaders.find(key);
		if (it != shaders.end())
		{
			return *it->second;
		}

		Shader* shader = new Shader(vertexPath, fragmentPath);
		shaders[key] = shader;
		return *shader;
	}

	Material& ResourceManager::GetMaterial(const std::string& vertexPath, const std::string& fragmentPath)
	{
		return GetMaterial(vertexPath + "|" + fragmentPath, vertexPath, fragmentPath);
	}

	Material& ResourceManager::GetMaterial(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath)
	{
		auto it = materials.find(name);
		if (it != materials.end())
		{
			return *it->second;
		}

		Shader& shader = GetShader(vertexPath, fragmentPath);
		Material* material = new Material(&shader);
		materials[name] = material;
		return *material;
	}

	Texture& ResourceManager::GetNoTexture()
	{
		if (!noTexture)
		{
			noTexture = new Texture();
		}
		return *noTexture;
	}

	Material& ResourceManager::GetDefaultTextureMaterial()
	{
		if (!defaultTextureShader)
		{
			defaultTextureShader = new Shader("../res/shaders/VertexTexture.shader", "../res/shaders/FragmentTexture.shader");
		}
		if (!defaultTextureMaterial)
		{
			defaultTextureMaterial = new Material(defaultTextureShader);
		}
		return *defaultTextureMaterial;
	}
}