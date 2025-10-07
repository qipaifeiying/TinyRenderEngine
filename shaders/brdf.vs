#version 460 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;
layout (location = 4) in vec3 tangent;
layout (location = 5) in vec3 biTangent;

out vec2 TexCoords;

void main()
{
    TexCoords = texCoord;
	gl_Position = vec4(position, 1.0);
}