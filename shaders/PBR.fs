#version 330 core
out vec4 FragColor;

in VS_OUT {
    vec3 FragPos;
    vec2 TexCoords;
    mat3 TBN;
} fs_in;

// ====== 纹理输入 ======
uniform sampler2D texture_diffuse1;     // Albedo
uniform sampler2D texture_normals1;     // Normal map
uniform sampler2D texture_lightmap1;    // AO
uniform sampler2D texture_emissive1;    // Emissive
uniform sampler2D texture_metalness1;   // Metallic+Roughness (G=rough, B=metallic)

// ====== 光照输入 ======
struct pointLight {
    vec3 position;
    vec3 color;
};
uniform pointLight pointLight1;
uniform vec3 viewPos;

// ====== 辅助函数 ======
vec3 getNormalFromMap()
{
    vec3 tangentNormal = texture(texture_normals1, fs_in.TexCoords).rgb;
    tangentNormal = tangentNormal * 2.0 - 1.0; // [0,1] → [-1,1]

    return normalize(fs_in.TBN * tangentNormal); // 转到世界空间
}

float DistributionGGX(vec3 N, vec3 H, float roughness)
{
    float a      = roughness * roughness;
    float a2     = a * a;
    float NdotH  = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float num   = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = 3.14159265 * denom * denom;
    return num / denom;
}

float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;

    float num   = NdotV;
    float denom = NdotV * (1.0 - k) + k;
    return num / denom;
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2  = GeometrySchlickGGX(NdotV, roughness);
    float ggx1  = GeometrySchlickGGX(NdotL, roughness);
    return ggx1 * ggx2;
}

vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(1.0 - cosTheta, 5.0);
}

// ====== 主流程 ======
void main()
{
    vec3 albedo    = pow(texture(texture_diffuse1, fs_in.TexCoords).rgb, vec3(2.2)); // gamma → linear
    vec3 emissive  = texture(texture_emissive1, fs_in.TexCoords).rgb;
    float ao       = texture(texture_lightmap1, fs_in.TexCoords).r;

    vec3 mrSample  = texture(texture_metalness1, fs_in.TexCoords).rgb;
    float roughness= clamp(mrSample.g, 0.05, 1.0); // 保证不为0
    float metallic = mrSample.b;

    vec3 N = getNormalFromMap();
    vec3 V = normalize(viewPos - fs_in.FragPos);
    vec3 L = normalize(pointLight1.position - fs_in.FragPos);
    vec3 H = normalize(V + L);

    float distance    = length(pointLight1.position - fs_in.FragPos);
    float attenuation = 1.0 / (distance * distance);
    vec3 radiance     = pointLight1.color * attenuation;

    // Cook-Torrance BRDF
    float NDF = DistributionGGX(N, H, roughness);
    float G   = GeometrySmith(N, V, L, roughness);
    vec3 F0   = mix(vec3(0.04), albedo, metallic);
    vec3 F    = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 numerator    = NDF * G * F;
    float denom       = 4.0 * max(dot(N,V), 0.0) * max(dot(N,L), 0.0) + 0.001;
    vec3 specular     = numerator / denom;

    vec3 kS = F;
    vec3 kD = (1.0 - kS) * (1.0 - metallic);

    float NdotL = max(dot(N, L), 0.0);
    vec3 Lo = (kD * albedo / 3.14159265 + specular) * radiance * NdotL;

    // 环境光 (AO 作用)
    vec3 ambient = vec3(0.03) * albedo * ao;

    vec3 color = ambient + Lo + emissive;
    color = color / (color + vec3(1.0)); // Reinhard tone mapping
    color = pow(color, vec3(1.0/2.2));   // gamma 校正

    FragColor = vec4(color, 1.0);
}
