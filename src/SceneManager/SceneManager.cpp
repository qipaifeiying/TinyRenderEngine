#include "SceneManager.h"
void SceneManager::startUp() {
    //加载默认场景
    LOG_INFO("加载默认场景");
    loadScene();

    //场景上传
    LOG_INFO("数据上传GPU");
    uploadScene();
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
void Scene::setSkyBox(SkyBox& skyBoxt) {
    skyBox = new SkyBox(skyBoxt);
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

void SceneManager::setDefaultLight() {

}

bool SceneManager::uploadScene() {
    std::shared_ptr<Scene> scene = getCurrentScene();
    if (!scene) {
        LOG_ERROR("当前场景为空");
        return false;
    }
    LOG_INFO("加载模型");
    auto models = scene->getModels();
    for (const auto& modelObj : models) {
        resourceManager->uploadModel(modelObj->getId());
    }
    LOG_INFO("加载天空盒");
    if (SkyBox* skyBox = scene->getSkyBox()) {
        skyBox->cubemapId = resourceManager->uploadCubemap();
        skyBox->irradianceId = resourceManager->cubemapToIrradiance();
        skyBox->meshGLId = resourceManager->uploadSkyBoxCubeMesh();
        skyBox->prefilterEnvMapId = resourceManager->createPrefilterEnvMap();
        skyBox->BRDFIntegrationMapId = resourceManager->createBRDFIntegrationMap();
    }
    return true;
}

uint32_t SceneManager::loadScene() {
    auto scene = std::make_shared<Scene>();

    //加载模型
    std::string patht = std::string(PROJECT_ROOT_DIR) + "\\resources\\models\\DamagedHelmet\\DamagedHelmet.gltf";
    std::string path = getAbsolutePath(patht);

    LOG_INFO("加载模型");
    uint32_t id = loadModel(path);
    std::shared_ptr<ModelObject> modelObj = std::make_shared<ModelObject>(id);

    LOG_INFO("设置默认灯光");
    //创建灯光
    std::shared_ptr<DirectionalLight> dirlight = std::make_shared<DirectionalLight>(glm::vec3(-1, -1, 0), 0.3);
    std::shared_ptr<PointLight> pointLight = std::make_shared<PointLight>(glm::vec3(1, 1, 1));

    scene->addLight(pointLight);
    
    //添加天空盒
    SkyBox* skyBox = new SkyBox();
    //skyBox->dir = std::string(PROJECT_ROOT_DIR) + "\\resources\\skyboxes\\default";
    skyBox->dir = std::string(PROJECT_ROOT_DIR)+"\\resources\\skyboxes\\barcelona\\barcelona.hdr";
    resourceManager->loadCubemap(skyBox->dir);

    scene->setSkyBox(*skyBox);

    scene->path = path;
    scene->name = getFilenameWithoutExtension(path);
    scene->addModelObject(modelObj);

    // 注册场景
    uint32_t sceneId = registerScene(scene);
    currentSceneId = sceneId;
    return sceneId;
}
uint32_t SceneManager::loadModel(std::string& path) {
    // 检查场景是否已加载
    if (scenePathMap.find(path) != scenePathMap.end()) {
        std::cerr << "Scene already loaded: " << path << std::endl;
        return -1;
    }
    //加载网格
    uint32_t id = resourceManager->loadModel(path);

    if (id == UINT32_MAX) {
        exit(2);
    }

    return id;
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

