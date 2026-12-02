#pragma once

#include "Core.h"
#include "Vector4.h"

#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

namespace engine
{
	class ENGINE_API Shader
	{
	private:

		friend class ResourceManager;

		Shader(const std::string& vertexShaderFilepath, const std::string& fragmentShaderFilepath);
		~Shader();

		unsigned int m_RendererID;
		std::unordered_map<std::string, int> m_UniformLocationCache;

		unsigned int CompileShader(unsigned int type, const std::string& source);
		unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader);
		int GetUniformLocation(const std::string& name);

	public:

		Shader(const Shader&) = delete;
		Shader& operator=(const Shader&) = delete;

		void Bind() const;
		void Unbind() const;

		void SetUniform(const std::string& name, int value);
		void SetUniform(const std::string& name, math::Vector4 value);
		void SetUniform(const std::string& name, glm::mat4& value);
	};
}