#pragma once
// 场景管理器，负责管理场景中的对象、光源和摄像机 CPU端数据管理

#include <string>
#include <memory>
#include <vector>
#include "ResourceManager/ResourceManager.h"
#include "Camera/Camera.h"
#include "Light.h"

class Transform {
public:
    glm::vec3 position;
    glm::quat rotation;
    glm::vec3 scale;
	Transform() : position(0.0f), rotation(1.0f, 0.0f, 0.0f, 0.0f), scale(1.0f) {}
};

class Model {

    std::vector<uint32_t> meshIds;          // 引用 ResourceManager 的 Mesh
    std::vector<uint32_t> textureIds;       // 引用 ResourceManager 的 Texture
    std::vector<uint32_t> materialIds;      // 引用 ResourceManager 的 Material
	
public:
    uint32_t id;                            // 唯一标识符
    std::string name;					    // 模型名称
    std::string path;                       // 模型路径
    Model(std::vector<uint32_t> meshIdst, std::vector<uint32_t> textureIdst, std::vector<uint32_t> materialIdst):
    meshIds(meshIdst),textureIds(textureIdst),materialIds(materialIdst){}
    Model() {}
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
};

class ModelManager {
    std::unordered_map<uint32_t, std::shared_ptr<Model>> modelIdMap; // 使用ID映射模型
	std::set<std::string> modelPathSet;         // 使用path确保唯一性
	uint32_t nextId = 0;
	std::shared_ptr<ResourceManager> resourceManager; // 引用资源管理器

public:
	ModelManager(std::shared_ptr<ResourceManager> resMgr) : resourceManager(resMgr) {}
	// 加载模型，返回模型ID
    uint32_t loadModel(const std::string& path) {

		// 检查模型是否已加载
        if (modelPathSet.find(path) != modelPathSet.end()) {
            std::cerr << "Model already loaded: " << path << std::endl;
            return -1;
		}
        return -1;
    }
	// 创建模型，返回模型ID
    uint32_t createModel(std::vector<uint32_t> meshIds, std::vector<uint32_t> textureIds, std::vector<uint32_t> materialIds) {
        auto model = std::make_shared<Model>(meshIds,textureIds,materialIds);
        return registerModel(model);
	}
    uint32_t registerModel(std::shared_ptr<Model> model) {
        if (nextId == UINT32_MAX) {
            std::cerr << "Maximum model ID reached." << std::endl;
            return -1;
        }
        modelIdMap[nextId] = model;
		model->id=nextId;
        return nextId++;
    }
    std::shared_ptr<Model> getModel(uint32_t id) {
        auto it = modelIdMap.find(id);
        if (it != modelIdMap.end()) {
            return it->second;
        }
        return nullptr;
	}
};

class SceneObject {
protected:
    Transform transform;
public:
	SceneObject() : transform(Transform()) {}
    virtual ~SceneObject() = default;
    virtual const Transform& getTransform() { return transform; }
    virtual void setTransform(const Transform& t) { transform = t; }
};

class ModelObject : public SceneObject {
    std::shared_ptr<Model> model; // 模型
public:
    ModelObject() {}
    ModelObject(std::shared_ptr<Model> modelt): model(modelt), SceneObject() {}
    ~ModelObject() {}
    const Transform& getTransform() { return transform; }
    void setTransform(const Transform& t) { transform = t; }
};

class LightObject :public SceneObject {
    std::shared_ptr<Light> light; // 光源
public:
    LightObject() {}
	LightObject(std::shared_ptr<Light> lightt) : light(lightt) {}
    const Transform& getTransform() { return transform; }
    void setTransform(const Transform& t) { transform = t; }
};

class Scene {
public:
	Scene(std::vector<std::shared_ptr<LightObject>> lightst, std::vector<std::shared_ptr<ModelObject>> modelst) :
        lights(lightst), models(modelst) {}
	Scene() {}
	~Scene() {}
    bool addLight(std::shared_ptr<LightObject> light) {
        lights.push_back(light);
        return true;
	}
    bool addModel(std::shared_ptr<ModelObject> model) {
        models.push_back(model);
        return true;
    }
    bool addLight(std::shared_ptr<Light> light) {
        lights.push_back(std::make_shared<LightObject>(light));
        return true;
    }
    bool addModel(std::shared_ptr<Model> model) {
        models.push_back(std::make_shared<ModelObject>(model));
        return true;
    }

    int id;        // 场景唯一标识符
    std::string name;   // 场景名称
    std::string path;   // 场景名称
private:
	std::vector<std::shared_ptr<LightObject>> lights; // 网格对象
	std::vector<std::shared_ptr<ModelObject>> models; // 模型对象
};

class SceneManager {
	std::set<std::string> scenePathSet; // 使用path确保唯一性
	std::unordered_map<uint32_t, std::shared_ptr<Scene>> scenes; // 场景ID到场景的映射
	uint32_t nextId;
	int currentSceneIndex;

public:
    //SceneManager();

    uint32_t loadScene(const std::string& path);
    uint32_t createScene();
    std::shared_ptr<Scene> getCurrentScene();
    std::shared_ptr<Scene> getScene(int id);
    uint32_t registerScene(std::shared_ptr<Scene> scene);
    bool removeScene(int id);

    int numScenes() const;
};
