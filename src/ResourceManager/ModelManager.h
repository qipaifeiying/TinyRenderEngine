#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <memory>
#include "Logger/Logger.h"

class Model {

    std::vector<uint32_t> meshIds;          // 引用 ResourceManager 的 Mesh
    std::vector<uint32_t> textureIds;       // 引用 ResourceManager 的 Texture
    std::vector<uint32_t> materialIds;      // 引用 ResourceManager 的 Material

public:
    uint32_t id;                            // 唯一标识符
    std::string name;					    // 模型名称
    std::string path;                       // 模型路径
    Model(std::vector<uint32_t> meshIdst, std::vector<uint32_t> textureIdst, std::vector<uint32_t> materialIdst) :
        meshIds(meshIdst), textureIds(textureIdst), materialIds(materialIdst), id(-1) {
    }
    Model() :id(-1), name(""), path("") {}

    ~Model() {}
    bool addMesh(uint32_t id) {
        meshIds.push_back(id);
        return true;
    }
    bool addTexture(uint32_t id) {
        textureIds.push_back(id);
        return true;
    }
    bool addMaterial(uint32_t id) {
        materialIds.push_back(id);
        return true;
    }
    const std::vector<uint32_t>& getMeshIds() {
        return meshIds;
    }
    const std::vector<uint32_t>& getTextureIds() {
        return textureIds;
    }
    const std::vector<uint32_t>& getMaterialIds() {
        return materialIds;
    }
};

class ModelManager {
    std::unordered_map<uint32_t, std::shared_ptr<Model>> modelIdMap; // 使用ID映射模型
    std::unordered_map<std::string, uint32_t> modelPathMap; // 使用Path映射模型
    std::unordered_map<std::string, uint32_t> modelNameMap; // 使用Name映射模型

    uint32_t nextId = 0;

public:
    ModelManager();
    // 加载模型，返回模型ID
    uint32_t loadModel(const std::string& path); 
    // 创建模型，返回模型ID
    uint32_t createModel(std::vector<uint32_t> meshIds, std::vector<uint32_t> textureIds, std::vector<uint32_t> materialIds);
    uint32_t registerModel(std::shared_ptr<Model> model);
    void removeModel(uint32_t id);
    std::shared_ptr<Model> getModel(uint32_t id);
};
