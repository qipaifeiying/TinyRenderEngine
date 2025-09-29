#include "ModelManager.h"

ModelManager::ModelManager() {}
// 加载模型，返回模型ID
uint32_t ModelManager::loadModel(const std::string& path) {

    // 检查模型是否已加载
    if (modelPathMap.find(path) != modelPathMap.end()) {
        LOG_ERROR("Model already loaded: {}", path);
        return -1;
    }
    return -1;
}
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