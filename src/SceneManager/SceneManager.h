#pragma once
// 场景管理器，负责管理场景中的对象、光源和摄像机 CPU端数据管理

#include <string>
#include <memory>
#include <vector>
#include <Utils/StringUtils.h>

#include "Light.h"
#include "Camera/Camera.h"
#include "ResourceManager/ResourceManager.h"
#include "PipelineState/PipelineState.h"
#include "ResourceManager/Cubemap.h"
#include "SceneObject.h"

//Scene存储的应该是modelObj和LightObj的索引?
class Scene {
public:
	Scene(std::vector<std::shared_ptr<LightObject>> lightst, std::vector<std::shared_ptr<ModelObject>> modelst) :
        lights(lightst), models(modelst),id(-1),name(""),path("") {}
	Scene():id(-1), name(""), path("") {}
	~Scene() {}

    bool addModelObject(std::shared_ptr<ModelObject> model) {
        models.push_back(model);
        return true;
    }
    bool addLight(std::shared_ptr<Light> light) {
        lights.push_back(std::make_shared<LightObject>(light));
        return true;
    }
    bool addLightObject(std::shared_ptr<LightObject> light) {
        lights.push_back(light);
        return true;
    }
    void setSkyBox(SkyBox&);
    SkyBox* getSkyBox() { return skyBox; }
	std::vector<std::shared_ptr<LightObject>>& getLights() { return lights; }
	std::vector<std::shared_ptr<ModelObject>>& getModels() { return models; }
    
    int id;        // 场景唯一标识符
    std::string name;   // 场景名称
    std::string path;   // 场景名称
private:
    SkyBox* skyBox;
	std::vector<std::shared_ptr<LightObject>> lights; // 网格对象
	std::vector<std::shared_ptr<ModelObject>> models; // 模型对象
};

class SceneManager {
    uint32_t nextId;
    int currentSceneId;
    std::unordered_map<std::string, uint32_t> scenePathMap;     // 使用path确保唯一性
    std::unordered_map<std::string, uint32_t> sceneNameMap;     // name
	std::unordered_map<uint32_t, std::shared_ptr<Scene>> sceneIdMap; // 场景ID到场景的映射
	std::shared_ptr<ResourceManager> resourceManager;
public:

	SceneManager(std::shared_ptr<ResourceManager> resMgr) : resourceManager(resMgr), nextId(0), currentSceneId(-1) {}
    void startUp();

    //CheckGLError("uploadScene ");
    std::shared_ptr<Scene> getCurrentScene();
    std::shared_ptr<Scene> getScene(int id);
    //场景切换，切换到指定场景
	bool switchCurrentScene(int id);
    bool removeScene(int id);

    void setDefaultLight();
    //从文件中加载场景
    uint32_t loadModel(std::string& path = std::string(PROJECT_ROOT_DIR) + "\\resources\\DamagedHelmet\\DamagedHelmet.gltf");
    bool uploadScene();
    uint32_t loadScene();

    uint32_t registerScene(std::shared_ptr<Scene> scene);
    
    int numScenes() const;
    bool SceneManager::setScene(uint32_t);

};
