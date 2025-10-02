#pragma once

#include <unordered_map>
#include <string>
#include <glm/glm.hpp>
#include <memory>

//AOS(Array of Structs)方式
struct Vertex {
    glm::vec3 position;     // 位置
    glm::vec3 normal;       // 法线
    glm::vec4 color;	    // 颜色
    glm::vec2 texCoord;     // 纹理
    glm::vec3 tangent;      // 切线
    glm::vec3 biTangent;    // 副切线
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
    std::vector<uint32_t> textures;
    const int& getVertexCount() { return vertices.size(); }
    const int& getIndexCount() { return indices.size(); }
};

class MeshManager {
    std::unordered_map<uint32_t, std::shared_ptr<Mesh>> meshIdMap;
    std::unordered_map<std::string, uint32_t> meshPathMap;
    std::unordered_map<std::string, uint32_t> meshNameMap;
    uint32_t nextId = 0;
public:

    Mesh* getMeshById(uint32_t id);
    Mesh* getMeshByPath(std::string path);
    Mesh* getMeshByName(std::string name);

    //uint32_t loadMesh();
    uint32_t registerMesh(std::shared_ptr<Mesh>);
};