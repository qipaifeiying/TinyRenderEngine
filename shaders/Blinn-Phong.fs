#version 330 core
struct pointLight{
    vec3 color;
    vec3 position;
};

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

out vec4 color;

uniform float shininess;    // 反光度
uniform vec3 viewPos;
uniform pointLight pointLight1;


uniform sampler2D texture_diffuse1;
uniform sampler2D texture_lightmap1;
uniform sampler2D texture_emissive1;
uniform sampler2D texture_normals1;
uniform sampler2D texture_metalness1;

void main(){
    vec3 lightcolor = pointLight1.color;
    vec3 lightpos = pointLight1.position;
    // ambient
    float ambientStrength = 0.1;
    vec3 ambient = ambientStrength * lightcolor;
    vec3 result = ambient*texture(texture_diffuse1, TexCoords).rgb;

    // diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightpos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = lightcolor * diff * texture(texture_diffuse1, TexCoords).rgb; 
    result+=diffuse;

    // specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);  
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = lightcolor * spec * texture(texture_lightmap1, TexCoords).rgb;  
    result+=specular;

    vec4 t1 = texture(texture_emissive1,TexCoords);
    // vec4 t3 = texture(texture_lightmap1,TexCoords);
    vec4 t2 = texture(texture_normals1,TexCoords);
    vec4 t4 = texture(texture_metalness1,TexCoords);
    
    color = vec4(result,1)+0.001*t2+0.001*t1+0.001*t4;
}
