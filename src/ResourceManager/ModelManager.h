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
#include <set>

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

//注意，枚举类型值从1开始
enum struct TextureType : int {
    DIFFUSE=1,        // 漫反射纹理
    SPECULAR,       // 高光纹理
    AMBIENT,        // 环境光纹理
    EMISSIVE,       // 自发光纹理
    HEIGHT,         // 高度图（常作为法线纹理）
    NORMALS,        // 法线纹理
    SHININESS,      // 光泽度纹理
    OPACITY,        // 透明度纹理
    DISPLACEMENT,   // 位移纹理
    LIGHTMAP,       // 光照贴图
    REFLECTION,     // 反射纹理
    //PBR材质
    BASE_COLOR,     //基础颜色纹理
    NORMAL_CAMERA,  //法线纹理，基于相机空间
    EMISSION_COLOR, //自发光颜色纹理
    METALNESS,      //金属度纹理
    DIFFUSE_ROUGHNESS,  //粗糙度纹理
    AMBIENT_OCCLUSION,  //环境光遮蔽纹理
    COUNT               //计数值
};

struct Texture {
    uint32_t id;
    TextureType type;
    std::string path;
    std::string name;   //对应shader中的名字

    int width, height, nrComponents;    // 像素通道数 number of components per pixel
    unsigned char* data;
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
    std::vector<uint32_t> textures;
    const int& getVertexCount() { return vertices.size(); }
    const int& getIndexCount() { return indices.size(); }
};

class TextureManager {
private:
    uint32_t nextId;
    std::unordered_map<uint32_t, std::shared_ptr<Texture>> textureIdMap;	// 纹理Id映射
    std::unordered_map<std::string, uint32_t> texturePathMap;	// 纹理Path映射
    std::unordered_map<std::string, uint32_t> textureNameMap;	// 纹理Path映射
public:
    TextureManager() { nextId = 0; }
    Texture* getTextureByPath(std::string path);
    Texture* getTextureById(uint32_t id);
    uint32_t registerTexture(std::shared_ptr<Texture> tmgr);
    uint32_t loadTexture(const std::string& path, aiTextureType type, std::string name);
    std::vector<uint32_t> loadMaterialTextures(aiMaterial* mat, std::string directory, aiTextureType type,std::string name);
    void removeTexture(uint32_t id) {};//stbi_image_free(texture->data);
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
    TextureManager* textureManager;

    uint32_t nextId = 0;

public:
    ModelManager(TextureManager* tmgr);
    // 加载模型，返回模型ID
    // 创建模型，返回模型ID
    uint32_t createModel(std::vector<uint32_t> meshIds, std::vector<uint32_t> textureIds);
    uint32_t registerModel(std::shared_ptr<Model> model);
    void removeModel(uint32_t id);
    std::shared_ptr<Model> getModel(uint32_t id);
    std::shared_ptr<Model> getModelByName(std::string name);
    std::shared_ptr<Model> getModelByPath(std::string path);

    uint32_t loadModel(const std::string& path);
    void processNode(std::shared_ptr<Model> model, std::string directory, aiNode* node, const aiScene* scene);
    std::shared_ptr<Mesh> processMesh(aiMesh* mesh, std::string directory, const aiScene* scene);
    std::vector<uint32_t> loadMaterial(aiMaterial* material, const std::string& directory);

};
