#version 330 core

in vec4 vColor;

uniform vec4 u_Color;

out vec4 fragColor;

void main()
{
	fragColor = vColor * u_Color;
}