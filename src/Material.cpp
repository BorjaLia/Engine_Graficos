#include "Material.h"
#include "Shader.h"
#include "Texture.h"

namespace engine
{
	Material::Material(Shader* shader)
		: m_Shader(shader),
		m_Texture(nullptr),
		m_Tint(utils::Color::white())
	{
	}

	Material::~Material()
	{
	}

	void Material::SetTexture(Texture* texture)
	{
		m_Texture = texture;
	}

	void Material::SetTint(utils::Color color)
	{
		m_Tint = color;
	}

	Shader* Material::GetShader() const
	{
		return m_Shader;
	}

	void Material::Bind() const
	{
		if (!m_Shader) return;

		m_Shader->Bind();

		if (m_Texture)
		{
			m_Texture->Bind(0);
			m_Shader->SetUniform("u_texture", 0);
		}
		m_Shader->SetUniform("u_Color", math::Vector4(m_Tint.r, m_Tint.g, m_Tint.b, m_Tint.a));
	}

	void Material::Unbind() const
	{
		if (!m_Shader) return;

		m_Shader->Unbind();
		if (m_Texture) m_Texture->Unbind();
	}
}