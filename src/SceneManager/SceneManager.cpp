#include "SceneManager.h"

bool LightObject::uploadData() {
    return true;
}
void LightObject::draw(RenderContext& rc, GLenum mode, bool hasIndex) {

}

std::shared_ptr<Scene> SceneManager::getCurrentScene() {
    auto it = sceneIdMap.find(currentSceneId);
    if (it == sceneIdMap.end()) {
        return nullptr;
    }
    return it->second;
}

std::shared_ptr<Scene> SceneManager::getScene(int id) {
    auto it = sceneIdMap.find(id);
    if (it != sceneIdMap.end()) {
        return it->second;
    }
    return nullptr;
}

int SceneManager::numScenes() const {
    return sceneIdMap.size();
}

bool SceneManager::switchCurrentScene(int id) {
    if(id<-1||id>= sceneIdMap.size()) {
        return false;
	}
    currentSceneId = id;
	return true;
}

uint32_t SceneManager::registerScene(std::shared_ptr<Scene> scene) {
    if (nextId == UINT32_MAX) {
        std::cerr << "Maximum model ID reached." << std::endl;
        return -1;
    }
    sceneIdMap[nextId] = scene;
    scene->id = nextId;
    sceneNameMap[scene->name] = nextId;
    scenePathMap[scene->path] = nextId;
    return nextId++;
}

bool SceneManager::removeScene(int id) {
    auto it = sceneIdMap.find(id);
    if (it != sceneIdMap.end()) {
        sceneNameMap.erase(sceneNameMap.find(it->second->name));
        scenePathMap.erase(scenePathMap.find(it->second->path));
        sceneIdMap.erase(it);
        return true;
    }
    return false;
}

void SceneManager::draw(uint32_t id) {

}
void SceneManager::draw() {
    
}
uint32_t SceneManager::loadDefaultScene() {

    //加载网格
    uint32_t id = resourceManager->loadMesh(std::string(PROJECT_ROOT_DIR) + "\\resources\\DamagedHelmet\\DamagedHelmet.gltf");

    //创建模型
    std::shared_ptr<Model> model = std::make_shared<Model>();
    model->addMesh(id);
    //注册model
    resourceManager->addModel(model);

    //创建灯光
    std::shared_ptr<DirectionalLight> light = std::make_shared<DirectionalLight>(glm::vec3(-1, -1, 0));
    
    //创建场景
    std::shared_ptr<Scene> scene = std::make_shared<Scene>();
    std::shared_ptr<ModelObject> modelObj = std::make_shared<ModelObject>(model->id);
    scene->addLight(light);

    scene->addModelObject(modelObj);

    //添加场景
    uint32_t sceneId = registerScene(scene);
    currentSceneId = sceneId;
    return sceneId;
}

bool SceneManager::uploadScene() {
    std::shared_ptr<Scene> scene = getCurrentScene();
    if (!scene) {
        LOG_ERROR("当前场景为空");
        return false;
    }
    auto models = scene->getModels();
    for (const auto& modelObj : scene->getModels()) {
        resourceManager->uploadModel(modelObj->getId());
    }
    for (const auto& lightObj : scene->getLights()) {

    }
    return true;
}

uint32_t SceneManager::loadScene(const std::string& path) {
    // 检查场景是否已加载
    if (scenePathMap.find(path) != scenePathMap.end()) {
        std::cerr << "Scene already loaded: " << path << std::endl;
        return -1;
    }

    // 这里添加实际的场景加载逻辑
    auto scene = std::make_shared<Scene>();
    scene->path = path;
    scene->name = "Scene from " + path; // 这里可以根据需要设置名称
    // 注册场景
    uint32_t sceneId = registerScene(scene);

    return sceneId;
}

bool SceneManager::setScene(uint32_t id) {
    auto it = sceneIdMap.find(id);
    if (it != sceneIdMap.end()) {
        return true;
    }
    else {
        return false;
    }
}

