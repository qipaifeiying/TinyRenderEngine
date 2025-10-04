#version 460 core
out vec4 FragColor;

in VS_OUT {
    vec3 FragPos;
    vec2 TexCoords;
    mat3 TBN;
} fs_in;

// ===== textures =====
uniform sampler2D texture_base_color1;   // albedo (sRGB usually)
uniform sampler2D texture_normals1;
uniform sampler2D texture_metalness1;   // G = roughness, B = metallic
uniform sampler2D texture_lightmap1;    // AO or baked light (depends)

// placeholders
uniform sampler2D texture_diffuse1;
uniform sampler2D texture_emissive1;
uniform sampler2D texture_diffuse_roughness1;

// ===== lights =====
struct pointLight { vec3 position; vec3 color; };
uniform pointLight pointLight1;
uniform vec3 viewPos;

// ===== control =====
// 0 = none, 1 = AO-only (use R as AO), 2 = baked multiply (indirect = albedo * lm * scale), 3 = baked add (lm * scale)
uniform int lightmapMode;        // MOD 1: 新增 lightmap 使用模式
uniform float bakedLightScale;   // MOD 2: 缩放 baked light 的强度
uniform bool albedoIsSRGB;       // MOD 3: 如果 true，把 albedo 转为线性；否则按线性读取
uniform bool framebufferIsSRGB;  // MOD 4: 如果 true，不要手动 gamma（framebuffer 做）
uniform bool debugLightmap;      // MOD 5: 直接输出 lightmap 方便调试

// ===== PBR util (unchanged) =====

// ====== 常用函数 ======
// GGX / Trowbridge-Reitz normal distribution function
float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a      = roughness*roughness;
    float a2     = a*a;
    float NdotH  = max(dot(N, H), 0.0);
    float NdotH2 = NdotH*NdotH;

    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = 3.1415926 * denom * denom;
    return a2 / denom;
}

// Geometry function (Schlick-GGX)
float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = (roughness + 1.0);
    float k = (r*r) / 8.0;
    return NdotV / (NdotV * (1.0 - k) + k);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2  = GeometrySchlickGGX(NdotV, roughness);
    float ggx1  = GeometrySchlickGGX(NdotL, roughness);
    return ggx1 * ggx2;
}

// Fresnel Schlick
vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(1.0 - cosTheta, 5.0);
}

// ===== debug helper =====
float lum(vec3 c){ return dot(c, vec3(0.2126, 0.7152, 0.0722)); }

void main()
{
    // ---- sample base textures ----
    vec3 albedoSamp = texture(texture_base_color1, fs_in.TexCoords).rgb;
    // MOD 3: albedo 线性化（可选）
    vec3 albedo = albedoIsSRGB ? pow(albedoSamp, vec3(2.2)) : albedoSamp;

    vec3 N = texture(texture_normals1, fs_in.TexCoords).rgb;
    N = normalize(fs_in.TBN * (N * 2.0 - 1.0));

    vec3 mr = texture(texture_metalness1, fs_in.TexCoords).rgb;
    float roughness = clamp(mr.g, 0.05, 1.0);
    float metallic  = mr.b;

    // ---- lightmap sample ----
    vec3 lm = texture(texture_lightmap1, fs_in.TexCoords).rgb; // 原始采样
    float ao = lm.r; // many AO maps are grayscale in R

    // MOD 5: debug mode -> 直接输出 lightmap (查看内容/强度/是否为灰度/HDR)
    if(debugLightmap){
        // 如果是 AO 想看单通道：显示 lm.r；否则显示 lm.rgb
        FragColor = vec4(lm, 1.0);
        return;
    }

    // ---- lighting math ----
    vec3 V = normalize(viewPos - fs_in.FragPos);
    vec3 L = normalize(pointLight1.position - fs_in.FragPos);
    vec3 H = normalize(V + L);
    float distance = length(pointLight1.position - fs_in.FragPos);
    float attenuation = 1.0 / (distance * distance);
    vec3 radiance = pointLight1.color * attenuation;

    // PBR BRDF (同你原实现)
    float NDF = DistributionGGX(N, H, roughness);
    float G = GeometrySmith(N, V, L, roughness);
    vec3 F0 = mix(vec3(0.04), albedo, metallic);
    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);
    vec3 numerator = NDF * G * F;
    float denom = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.001;
    vec3 specular = numerator / denom;
    vec3 kS = F;
    vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);
    float NdotL = max(dot(N, L), 0.0);
    vec3 Lo = (kD * albedo / 3.1415926 + specular) * radiance * NdotL;

    // ---- build baked/indirect contribution depending on mode ----
    vec3 bakedContrib = vec3(0.0);
    if(lightmapMode == 1){
        // MOD (AO-only): AO 仅影响漫反射 (已经取得 ao)
        // bakedContrib = 0 here; AO will be used in ambient term below
        bakedContrib = vec3(0.0);
    } else if(lightmapMode == 2){
        // MOD (baked multiply): 把 baked light 与 albedo 相乘 (常见的做法)
        // 注意：lm 应该是线性（如果是 sRGB，要先转线性）
        vec3 lmLinear = lm; // 如果 lm 存为 sRGB，请改为 pow(lm, vec3(2.2))
        bakedContrib = albedo * lmLinear * bakedLightScale;
    } else if(lightmapMode == 3){
        // MOD (baked additive): 直接相加（通常会导致灰或偏亮，仅用于调试）
        bakedContrib = lm * bakedLightScale;
    }

    // ---- ambient (AO 只影响漫反射) ----
    vec3 ambient = vec3(0.03) * albedo * ao; // AO 乘漫反射

    // placeholders/emissive (保持很小或按纹理)
    vec3 emissive = texture(texture_emissive1, fs_in.TexCoords).rgb;

    // ---- final linear color ----
    vec3 color = ambient + Lo + bakedContrib + emissive + 0.000001 * (texture(texture_diffuse1, fs_in.TexCoords).rgb
                                                                     + texture(texture_diffuse_roughness1, fs_in.TexCoords).rgb);

    // ---- tonemap + gamma handling ----
    vec3 mapped = color / (color + vec3(1.0)); // Reinhard
    if(framebufferIsSRGB){
        // MOD 4: 如果 framebuffer 是 sRGB（GL_FRAMEBUFFER_SRGB 已启用并且 backbuffer 支持），
        // 不要做 pow(1/2.2)，让 GPU 做输出转换
        // FragColor = vec4(mapped, 1.0);
        FragColor = vec4(mapped*0.0001+(1,0,0), 1.0);
    } else {
        FragColor = vec4(pow(mapped, vec3(1.0/2.2)), 1.0);
    }
}
