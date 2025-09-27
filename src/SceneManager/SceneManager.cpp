#include "SceneManager.h"

//SceneManager::SceneManager() {
//    currentSceneIndex = 0; 
//}
bool ModelObject::uploadData() {
     meshGL = &resourceManager->getGpuResourceManager()->uploadMesh(meshId);
     return true;
}
void ModelObject::bindMesh() {
    glBindVertexArray(meshGL->vao);
}
void ModelObject::unBindMesh() {
    glBindVertexArray(0);
}
void ModelObject::draw(RenderContext& rc,GLenum mode,bool hasIndex) {
    bindMesh();
    rc.useShaderProgram();
    rc.setMat4("model", getModelMatrix());
    if (!hasIndex) {
        glDrawArrays(mode, 0, getVertexCount());
    }
    else {
        glDrawElements(mode, getIndexCount(),GL_UNSIGNED_INT,0);
    }
}
bool LightObject::uploadData() {
    return true;
}
void LightObject::draw(RenderContext& rc, GLenum mode, bool hasIndex) {

}

void Scene::draw(RenderContext& rc, Camera& camera) {
    rc.useShaderProgram();
    rc.setMat4("view", camera.getViewMatrix()); // 视图矩阵
    rc.setMat4("projection", camera.getPerspectiveMatrix()); // 视图矩阵
    // 遍历场景中的模型和光源，执行渲染逻辑
    for (const auto& modelObj : models) {
        // 获取模型数据并进行渲染
        // 这里假设有一个函数 renderModel 来处理具体的渲染
        // renderModel(modelObj);
        modelObj->draw(rc);
    }
    for (const auto& lightObj : lights) {
        // 获取光源数据并进行处理
        // 这里假设有一个函数 processLight 来处理光源
        // processLight(lightObj);
    }
}

std::shared_ptr<Scene> SceneManager::getCurrentScene() {
    auto it = scenes.find(currentSceneId);
    if (it == scenes.end()) {
        return nullptr;
    }
    return it->second;
}

std::shared_ptr<Scene> SceneManager::getScene(int id) {
    auto it = scenes.find(id);
    if (it != scenes.end()) {
        return it->second;
    }
    return nullptr;
}

int SceneManager::numScenes() const {
    return scenes.size();
}

bool SceneManager::switchCurrentScene(int id) {
    if(id<-1||id>=scenes.size()) {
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
void SceneManager::draw(uint32_t id) {

}
void SceneManager::draw() {
    
}
uint32_t SceneManager::createScene() {

    //加载网格
    uint32_t id = resourceManager->getCpuResourceManager()->loadMesh(std::string(PROJECT_ROOT_DIR) + "\\resources\\DamagedHelmet\\DamagedHelmet.gltf");

    //创建模型
    std::shared_ptr<Model> model = std::make_shared<Model>();
    model->addMesh(id);

    //添加灯光
    std::shared_ptr<DirectionalLight> light = std::make_shared<DirectionalLight>(glm::vec3(-1, -1, 0));

    //创建相机？
    
    //创建场景
    std::shared_ptr<Scene> scene = std::make_shared<Scene>();

    scene->addLight(light);
    scene->addModel(model);

    //添加场景
    uint32_t sceneId = registerScene(scene);

    return sceneId;
}

bool SceneManager::uploadScene() {
    auto it = scenes.find(currentSceneId);
    if (it == scenes.end()) {
        return false;
    }
    std::shared_ptr<Scene> scene = it->second;
    for (const auto& modelObj : scene->getModels()) {
        resourceManager->getGpuResourceManager()->uploadMesh(modelObj->getId());
    }
    for (const auto& lightObj : scene->getLights()) {

    }
}

uint32_t SceneManager::loadScene(const std::string& path) {
    // 检查场景是否已加载
    if (scenePathSet.find(path) != scenePathSet.end()) {
        std::cerr << "Scene already loaded: " << path << std::endl;
        return -1;
    }

    // 这里添加实际的场景加载逻辑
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

