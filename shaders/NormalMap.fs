#version 330 core

struct pointLight{
    vec3 color;
    vec3 position;
};
uniform pointLight pointLight1;

in vec3 FragPos;
in vec2 TexCoords;
in mat3 TBN;
in vec3 Normal;

out vec4 FragColor;

uniform float shininess;    // 反光度
uniform vec3 viewPos;

uniform sampler2D texture_diffuse1;
uniform sampler2D texture_lightmap1;
uniform sampler2D texture_emissive1;
uniform sampler2D texture_normals1;
uniform sampler2D texture_metalness1;


void main()
{
    // 取出贴图
    vec3 albedo   = texture(texture_diffuse1, TexCoords).rgb;
    vec3 emissive = texture(texture_emissive1, TexCoords).rgb;
    float ao      = texture(texture_lightmap1, TexCoords).r;
    vec3 mr       = texture(texture_metalness1, TexCoords).rgb;
    float roughness = mr.g; // 粗糙度
    float metallic  = mr.r; // 金属度 (可忽略)

    // 法线（如果有法线贴图）
    vec3 normal = texture(texture_normals1, TexCoords).rgb;
    normal = normalize(normal * 2.0 - 1.0);
    normal = normalize(TBN * normal);

    // 光照方向
    vec3 lightDir = normalize(pointLight1.position - FragPos);
    vec3 viewDir  = normalize(viewPos - FragPos);

    // 漫反射
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diff * albedo * pointLight1.color;

    // 高光 (Blinn-Phong)
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfDir), 0.0), mix(32.0, 2.0, roughness)); 
    vec3 specular = spec * pointLight1.color * 0.5;

    // 环境光 (受AO影响)
    vec3 ambient = 0.1 * albedo * ao;

    // 最终颜色
    vec3 color = ambient + diffuse + specular + emissive+ vec3(shininess*0.0000001,0,0);

    FragColor = vec4(color, 1.0);
}