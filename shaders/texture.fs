#version 460 core

out vec4 FragColor;

// in vec3 Color;
in vec2 TexCoords;

uniform sampler2D texture_diffuse1;

void main()
{
    // vec4 t = texture(texture_diffuse1, TexCoords);
    FragColor = texture(texture_diffuse1, TexCoords);
    // FragColor = vec4(1,0,0,1);
}