#version 460 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;
layout (location = 4) in vec3 tangent;
layout (location = 5) in vec3 biTangent;

out VS_OUT {
    vec3 FragPos;
    vec2 TexCoords;
    mat3 TBN;
} vs_out;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;


void main(){
    gl_Position = projection*view*model*vec4(position,1.0f);
    vs_out.FragPos = vec3(model * vec4(position, 1.0));
    vs_out.TexCoords = texCoord;

    // 法线贴图
    vec3 T = normalize(mat3(model) * tangent);
    vec3 B = normalize(mat3(model) * biTangent);
    vec3 N = normalize(transpose(inverse(mat3(model))) * normal);
    vs_out.TBN = transpose(mat3(T, B, N));
}
