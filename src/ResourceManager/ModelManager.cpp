#include "ModelManager.h"

ModelManager::ModelManager() {}

// 创建模型，返回模型ID
uint32_t ModelManager::createModel(std::vector<uint32_t> meshIds, std::vector<uint32_t> textureIds, std::vector<uint32_t> materialIds) {
    auto model = std::make_shared<Model>(meshIds, textureIds, materialIds);
    return registerModel(model);
}

uint32_t ModelManager::registerModel(std::shared_ptr<Model> model) {
    if (nextId == UINT32_MAX) {
        LOG_ERROR("Maximum model ID reached.");
        return UINT32_MAX;
    }
    modelIdMap[nextId] = model;
    model->id = nextId;
    modelPathMap[model->path] = nextId;
    modelNameMap[model->name] = nextId;
    return nextId++;
}
void ModelManager::removeModel(uint32_t id) {
    auto it = modelIdMap.find(id);
    if (it == modelIdMap.end()) {
        return;
    }
    modelNameMap.erase(modelNameMap.find(it->second->name));
    modelPathMap.erase(modelPathMap.find(it->second->path));
    modelIdMap.erase(it);
}
std::shared_ptr<Model> ModelManager::getModel(uint32_t id) {
    auto it = modelIdMap.find(id);
    if (it != modelIdMap.end()) {
        return it->second;
    }
    return nullptr;
}
std::shared_ptr<Model> ModelManager::getModelByName(std::string name) {
    auto it = modelNameMap.find(name);
    if (it != modelNameMap.end()) {
        return modelIdMap[it->second];
    }
    return nullptr;
}
std::shared_ptr<Model> ModelManager::getModelByPath(std::string path) {
    auto it = modelPathMap.find(path);
    if (it != modelPathMap.end()) {
        return modelIdMap[it->second];
    }
    return nullptr;
}
