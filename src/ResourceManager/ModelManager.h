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

#include "TextureManager.h"
#include "Utils/StringUtils.h"
#include "MeshManager.h"



class SkyBox {
    
    //天空盒纹理路径
    std::vector<std::string>texture_faces= {""};
};

class Model
{
public:
    std::vector<uint32_t>& getMeshes();
    Model();
    uint32_t id;
    std::string path;
    std::string name;

private:
    std::vector<uint32_t> meshes;
    //std::string directory;
    bool gammaCorrection;
};

class ModelManager {
    std::unordered_map<uint32_t, std::shared_ptr<Model>> modelIdMap; // 使用ID映射模型
    std::unordered_map<std::string, uint32_t> modelPathMap; // 使用Path映射模型
    std::unordered_map<std::string, uint32_t> modelNameMap; // 使用Name映射模型
    TextureManager* textureManager;
    MeshManager* meshManager;

    uint32_t nextId = 0;

public:
    ModelManager(TextureManager* tmgr, MeshManager* mmger);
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
