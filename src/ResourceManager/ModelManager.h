#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <memory>
#include <glm/glm.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <iostream>

#include <glad/glad.h>
#include "Logger/Logger.h"
#include "stb_image.h"
#include "Utils/StringUtils.h"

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

enum struct TextureType : int {
    DIFFUSE,    //漫反射
    SPECULAR,   //镜面反射
    NORMAL,     //法线贴图
    HEIGHT      //高度贴图
};
struct Texture {
    uint32_t id;
    TextureType type;
    std::string path;
    std::string name;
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
    std::vector<std::shared_ptr<Texture>> textures;
    const int& getVertexCount() { return vertices.size(); }
    const int& getIndexCount() { return indices.size(); }
};

class TextureManager {
private:
    // model data 
    std::unordered_map<uint32_t, std::shared_ptr<Texture>> textureIdMap;	// 纹理Id映射
    std::unordered_map<std::string, uint32_t> texturePathMap;	// 纹理Path映射
public:
    uint32_t getTextureByPath(std::string path);
    uint32_t addTexture(std::shared_ptr<Texture> tmgr);
};

class Model
{
public:
    std::vector<std::shared_ptr<Mesh>>& getMeshes();
    Model();
    uint32_t id;
    std::string path;
    std::string name;

private:
    std::vector<std::shared_ptr<Mesh>> meshes;
    //std::string directory;
    bool gammaCorrection;
};

class ModelManager {
    std::unordered_map<uint32_t, std::shared_ptr<Model>> modelIdMap; // 使用ID映射模型
    std::unordered_map<std::string, uint32_t> modelPathMap; // 使用Path映射模型
    std::unordered_map<std::string, uint32_t> modelNameMap; // 使用Name映射模型
    std::shared_ptr<TextureManager> textureManager;

    uint32_t nextId = 0;

public:
    ModelManager();
    // 加载模型，返回模型ID
    // 创建模型，返回模型ID
    uint32_t createModel(std::vector<uint32_t> meshIds, std::vector<uint32_t> textureIds);
    uint32_t registerModel(std::shared_ptr<Model> model);
    void removeModel(uint32_t id);
    std::shared_ptr<Model> getModel(uint32_t id);
    std::shared_ptr<Model> getModelByName(std::string name);
    std::shared_ptr<Model> getModelByPath(std::string path);

    uint32_t loadModel(const std::string& path);
    void processNode(std::shared_ptr<Model> model,aiNode* node, const aiScene* scene);
    std::shared_ptr<Mesh> processMesh(aiMesh* mesh, const aiScene* scene);
    std::vector<std::shared_ptr<Texture>> loadMaterialTextures(aiMaterial* mat, aiTextureType type);
    uint32_t TextureFromFile(const std::string& path);
};
