#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

out vec4 color;

uniform sampler2D texture_diffuse1;
uniform sampler2D texture_emissive1;
uniform sampler2D texture_normals1;
uniform sampler2D texture_lightmap1;
uniform sampler2D texture_metalness1;



void main(){

    vec4 t1 = texture(texture_emissive1,TexCoords);
    vec4 t2 = texture(texture_normals1,TexCoords);
    vec4 t3 = texture(texture_lightmap1,TexCoords);
    vec4 t4 = texture(texture_metalness1,TexCoords);

    color = texture(texture_diffuse1, TexCoords)+0.001*t1+0.001*t2+0.001*t3+0.001*t4;
}