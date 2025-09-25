#include "SceneManager.h"

//SceneManager::SceneManager() {
//    currentSceneIndex = 0; 
//}
std::shared_ptr<Scene> SceneManager::getCurrentScene() {
    if (currentSceneIndex < 0 || currentSceneIndex >= scenes.size()) {
        return nullptr;
    }
    return scenes[currentSceneIndex];
}
std::shared_ptr<Scene> SceneManager::getScene(int id) {
    auto it = scenes.find(id);
    if (it != scenes.end()) {
        return it->second;
    }
    return nullptr;
}
int SceneManager::numScenes() const { return scenes.size(); }

uint32_t SceneManager::registerScene(std::shared_ptr<Scene> scene) {
    if (nextId == UINT32_MAX) {
        std::cerr << "Maximum model ID reached." << std::endl;
        return -1;
    }
    scenes[nextId] = scene;
    scene->id = nextId;
    return nextId++;
}

bool SceneManager::removeScene(int id) {
    auto it = scenes.find(id);
    if (it != scenes.end()) {
        scenePathSet.erase(it->second->path);
        scenes.erase(it);
        return true;
    }
    return false;
}

uint32_t SceneManager::createScene() {
	std::shared_ptr<Scene> scene = std::make_shared<Scene>();
	std::shared_ptr<Model> model = std::make_shared<Model>();
	std::shared_ptr<Light> light = std::make_shared<DirectionalLight>();

    return registerScene(scene);
}

uint32_t SceneManager::loadScene(const std::string& path) {
    // 检查场景是否已加载
    if (scenePathSet.find(path) != scenePathSet.end()) {
        std::cerr << "Scene already loaded: " << path << std::endl;
        return -1;
    }
    // 这里添加实际的场景加载逻辑
    // For demonstration, we create an empty scene
    auto scene = std::make_shared<Scene>();
    scene->path = path;
    scene->name = "Scene from " + path; // 这里可以根据需要设置名称
    // 注册场景
    uint32_t sceneId = registerScene(scene);
    if (sceneId != -1) {
        scenePathSet.insert(path);
    }
    return sceneId;
}