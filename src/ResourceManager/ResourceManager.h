#pragma once
/* 资源管理器，负责加载和管理各种资源如网格、材质、纹理等
* CPU端数据加载和管理
*/
#include <vector>
#include <memory>
#include <iostream>

#include <unordered_map>
#include <string>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 position;     // 位置
    glm::vec3 normal;       // 法线
    glm::vec2 texCoord;     // 纹理
    glm::vec3 color;	    // 颜色
    glm::vec3 tangent;      // 切线
	glm::vec3 biTangent;    // 副切线
};

struct Mesh {
	bool hasNormal = false;
	bool hasTexCoord = false;
	bool hasTangent = false;
	bool hasBiTangent = false;
	bool hasColor = false;
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
	std::vector<uint32_t> textureIDs; // 关联的纹理ID列表
};

struct Texture {
    int width, height;
    std::vector<unsigned char> data;
};

class Material {
    std::string name;
    std::unordered_map<std::string, std::shared_ptr<Texture>> textures;
};

class ResourceManager {
public:
    std::shared_ptr<Mesh> loadMesh(const std::string& path);
    std::shared_ptr<Material> loadMaterial(const std::string& path);
    std::shared_ptr<Texture> loadTexture(const std::string& path);
private:
    std::unordered_map<std::string, std::shared_ptr<Mesh>> meshCache;
    std::unordered_map<std::string, std::shared_ptr<Material>> materialCache;
    std::unordered_map<std::string, std::shared_ptr<Texture>> textureCache;
};
