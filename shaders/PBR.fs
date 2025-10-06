#version 460 core
out vec4 FragColor;

in VS_OUT {
    vec3 FragPos;
    vec2 TexCoords;
    mat3 TBN;
} fs_in;

// ===== textures =====
uniform sampler2D texture_base_color1;  // albedo (sRGB usually) 物体自身的颜色，纹理
uniform sampler2D texture_normals1;     //法线贴图
uniform sampler2D texture_metalness1;   // G = roughness, B = metallic  金属度，粗糙度
uniform sampler2D texture_lightmap1;    // AO 环境光遮蔽
uniform sampler2D texture_emissive1;    // 自发光

// placeholders
uniform sampler2D texture_diffuse1;
uniform sampler2D texture_diffuse_roughness1;

// uniform samplerCube skybox;
uniform samplerCube irradianceMap;
uniform samplerCube prefilterMap;
uniform sampler2D brdfLUT;
// ===== lights =====
struct pointLight { vec3 position; vec3 color; };
uniform pointLight pointLight1;
uniform vec3 viewPos;


// ===== PBR util =====

// ====== 常用函数 ======
// GGX / Trowbridge-Reitz 法线分布函数
float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a      = roughness*roughness;
    float a2     = a*a;
    float NdotH  = max(dot(N, H), 0.0);
    float NdotH2 = NdotH*NdotH;

    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = 3.1415926 * denom * denom;
    return a2 / denom;
}

// Geometry function (Schlick-GGX) 几何函数
float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = (roughness + 1.0);
    float k = (r*r) / 8.0;      //k值为roughness的重映射，区别在于直接光照和IBL光照，这里是直接光照
    return NdotV / (NdotV * (1.0 - k) + k);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2  = GeometrySchlickGGX(NdotV, roughness);
    float ggx1  = GeometrySchlickGGX(NdotL, roughness);
    return ggx1 * ggx2;
}

// Fresnel Schlick 菲涅尔方程，F0基础反射率
vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(1.0 - cosTheta, 5.0);
}
vec3 fresnelSchlickRoughness(float cosTheta, vec3 F0, float roughness)
{
    return F0 + (max(vec3(1.0 - roughness), F0) - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

void main()
{
    // ---- 采样反照率（物体自身颜色） ----
    vec3 albedoSamp = texture(texture_base_color1, fs_in.TexCoords).rgb;
    vec3 albedo = albedoSamp;

    // 法线采样
    vec3 N = texture(texture_normals1, fs_in.TexCoords).rgb;
    N = normalize(fs_in.TBN * (N * 2.0 - 1.0));
    
    //粗糙度金属度采样
    vec3 mr = texture(texture_metalness1, fs_in.TexCoords).rgb;
    float roughness = clamp(mr.g, 0.05, 1.0);
    float metallic  = mr.b;

    // ---- lightmap sample ----
    vec3 lm = texture(texture_lightmap1, fs_in.TexCoords).rgb; // 原始采样
    float ao = lm.r; // many AO maps are grayscale in R


    // ---- 直接光照 灯光 ----
    vec3 V = normalize(viewPos - fs_in.FragPos);
    vec3 L = normalize(pointLight1.position - fs_in.FragPos);
    vec3 H = normalize(V + L);
    vec3 R = reflect(-V, N); 

    float distance = length(pointLight1.position - fs_in.FragPos);
    float attenuation = 1.0 / (distance * distance);    //衰减
    vec3 radiance = pointLight1.color * attenuation;

    // PBR BRDF
    float NDF = DistributionGGX(N, H, roughness);
    float G = GeometrySmith(N, V, L, roughness);
    vec3 F0 = mix(vec3(0.04), albedo, metallic);
    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);
    vec3 nominator = NDF * G * F;
    float denom = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = nominator / denom;

    vec3 kS = F;
    vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);
    float NdotL = max(dot(N, L), 0.0);
    vec3 Lo = (kD * albedo / 3.1415926 + specular) * radiance * NdotL;


    // ---- 漫反射辐照 (使用立方体贴图卷积辐照度结果) ----
    F = fresnelSchlickRoughness(max(dot(N, V), 0.0), F0, roughness);
    kS=F;
    kD=(1-kS)*(1.0 - metallic);

    vec3 irradiance   = texture(irradianceMap, N).rgb;
    vec3 diffuse      = irradiance * albedo;
    
    // sample both the pre-filter map and the BRDF lut and combine them together as per the Split-Sum approximation to get the IBL specular part.
    const float MAX_REFLECTION_LOD = 4.0;
    vec3 prefilteredColor = textureLod(prefilterMap, R,  roughness * MAX_REFLECTION_LOD).rgb;    
    vec2 brdf  = texture(brdfLUT, vec2(max(dot(N, V), 0.0), roughness)).rg;
    specular = prefilteredColor * (F * brdf.x + brdf.y);

    vec3 ambient = (kD * diffuse + specular) * ao;

    // emissive 自发光(按纹理)
    vec3 emissive = texture(texture_emissive1, fs_in.TexCoords).rgb;

    // ---- 最终的线性颜色 ----
    vec3 color = ambient + Lo + emissive + 0.000001 * (texture(texture_diffuse1, fs_in.TexCoords).rgb
                                                                     + texture(texture_diffuse_roughness1, fs_in.TexCoords).rgb);

    // ---- tonemap 色调映射 ----
    //色调映射（Tone Mapping）算法 ——Reinhard 色调映射的简化实现。它的核心作用是将高动态范围（HDR）图像的亮度范围压缩到低动态范围（LDR），同时尽可能保留图像的细节和对比度，避免直接转换导致的过曝或丢失暗部细节。
    vec3 mapped = color / (color + vec3(1.0)); // Reinhard

    // FragColor = vec4((mapped+envSpecular)*0.00000001+vec3(1,0,0), 1.0);
    FragColor = vec4(mapped, 1.0);
}
