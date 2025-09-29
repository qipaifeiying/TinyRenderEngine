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
#include <set>
#include "Utils/StringUtils.h"

//AOS(Array of Structs)方式
struct Vertex {
    glm::vec3 position;     // 位置
    glm::vec3 normal;       // 法线
    glm::vec2 texCoord;     // 纹理
    glm::vec3 color;	    // 颜色
    glm::vec3 tangent;      // 切线
	glm::vec3 biTangent;    // 副切线
};

struct Mesh {
	uint32_t id;        // 唯一标识符
	std::string name;   // 网格名称
	std::string path;   // 网格路径
	bool hasNormal = false;
	bool hasTexCoord = false;
	bool hasTangent = false;
	bool hasBiTangent = false;
	bool hasColor = false;

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    const int& getVertexCount() { return vertices.size(); }
    const int& getIndexCount() { return indices.size(); }
};

//SOA（Struct of Arrays） 方式
//struct Mesh {
//	uint32_t id;        // 唯一标识符
//	std::string name;   // 网格名称
//    std::vector<glm::vec3> positons;
//    std::vector<glm::vec2> texCoords;
//    std::vector<glm::vec3> colors;
//    std::vector<glm::vec3> normals;
//    std::vector<glm::vec3> tangents;
//    std::vector<glm::vec3> biTangents;
//
//    std::vector<uint32_t> indices;
//	//std::vector<uint32_t> textureIDs; // 关联的纹理ID列表
//};

struct Texture {
    uint32_t id; // 唯一标识符
	std::string name;
	std::string path; // 纹理路径
    int width, height;
    std::vector<unsigned char> data;
};

class Material {
    uint32_t id; // 唯一标识符
    std::string name;
    std::unordered_map<std::string, std::shared_ptr<Texture>> textures;
};

class CPUResourceLoader {
public:
    static std::shared_ptr<Mesh> loadMeshFromFile(const std::string& path);
    static std::shared_ptr<Material> loadMaterialFromFile(const std::string& path);
	static std::shared_ptr<Texture> loadTextureFromFile(const std::string& path);
};

class MeshManager {
	uint32_t nextId = 0;
    std::unordered_map<uint32_t, std::shared_ptr<Mesh>> meshIdMap;  // 使用ID映射网格
    std::unordered_map<std::string, uint32_t> meshPathMap;          // 使用Path映射网格

public:
    uint32_t loadMesh(const std::string& path) {
        std::string absolutePath = getAbsolutePath(path);
        std::string relativePath = getRelativePath(path);
        if(meshPathMap.find(absolutePath) != meshPathMap.end()) {
            std::cerr << "Mesh already loaded: " << absolutePath << std::endl;
            return -1;
		}
        std::shared_ptr<Mesh> mesh = CPUResourceLoader::loadMeshFromFile(absolutePath);
        if(mesh) {
			mesh->path = relativePath;
			mesh->name = getFilenameWithoutExtension(absolutePath);

            return registerMesh(mesh);
        }
	}
    uint32_t registerMesh(std::shared_ptr<Mesh> mesh) {
        if(nextId == UINT32_MAX) {
            std::cerr << "Maximum mesh ID reached." << std::endl;
            return -1;
		}
		meshIdMap[nextId] = mesh;
		mesh->id = nextId;
        meshPathMap[mesh->path] = nextId;
        
        return nextId++;
	}
    std::shared_ptr<Mesh> getMesh(uint32_t id) {
		auto it = meshIdMap.find(id);
        if(it != meshIdMap.end()) {
            return it->second;
        }
        return nullptr;
	}
    bool removeMesh(uint32_t id) {
		auto it = meshIdMap.find(id);
        if (it != meshIdMap.end()) {
            std::string path = it->second->path;
            meshPathMap.erase(meshPathMap.find(path));
            meshIdMap.erase(it);
            return true;
        }
        return false;
    }
};

class TextureManager {
    uint32_t nextID = 0;
    std::unordered_map<uint32_t, std::shared_ptr<Texture>> textureMap; // 使用ID映射网格
public:

};
class MaterialManager {
    uint32_t nextID = 0;
	std::unordered_map<uint32_t, std::shared_ptr<Material>> materialMap; // 使用ID映射网格
public:
};

class CPUResourceManager {
public:
    uint32_t loadMesh(const std::string& path);
    uint32_t loadMaterial(const std::string& path);
    uint32_t loadTexture(const std::string& path);
	std::shared_ptr<Mesh> getMesh(uint32_t id);
private:
	std::shared_ptr<MeshManager> meshManager = std::make_shared<MeshManager>();
	std::shared_ptr<TextureManager> textureManager = std::make_shared<TextureManager>();
	std::shared_ptr<MaterialManager> materialManager = std::make_shared<MaterialManager>();
};
