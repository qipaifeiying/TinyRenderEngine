#pragma once
// 场景管理器，负责管理场景中的对象、光源和摄像机 CPU端数据管理

#include <string>
#include <memory>
#include <vector>

#include "Light.h"
#include "Camera/Camera.h"
#include "ResourceManager/ResourceManager.h"
#include "RenderContext/RenderContext.h"

class Transform {
protected:
    glm::vec3 position;
    glm::quat rotation;
    glm::vec3 scale;
    glm::mat4 modelMatrix;
    bool dirty;
public:
    Transform() : position(0.0f), rotation(1.0f, 0.0f, 0.0f, 0.0f), scale(1.0f), dirty(false) {
        updateMatrix();
    }
    void setPos(glm::vec3 pos) {
        position = pos;
        dirty = true;
    }
    void setRot(glm::quat rot) {
        rotation = rot;
        dirty = true;
    }
    void setRot(glm::mat4 rot) {
        rotation = glm::quat_cast(rot);
        dirty = true;
    }
    void setScale(glm::vec3 scalet) {
        scale = scalet;
        dirty = true;
    }

    void updateMatrix() {
        // 设置模型的变换矩阵
        modelMatrix = glm::mat4(1.0f);
        // 应用平移、旋转和缩放
        modelMatrix = glm::scale(modelMatrix, scale);
        modelMatrix = glm::mat4_cast(rotation) * modelMatrix;
        modelMatrix = glm::translate(modelMatrix, position);
        dirty = false;
    }
    const glm::mat4& getModelMatrix() {
        if (dirty) {
            updateMatrix();
        }
        return modelMatrix;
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
    
    uint32_t modelId; // 模型
    const MeshGL* meshGL;
public:
    ModelObject() {}
    ModelObject(uint32_t meshIdt) : SceneObject(), modelId(meshIdt) { }
    ~ModelObject() {}
    const Transform& getTransform() const{ return transform; }
    void setTransform(const Transform& t) { transform = t; }
    const uint32_t& getId() const { return modelId; }
    const glm::mat4& getModelMatrix() { return transform.getModelMatrix(); }
    const int& getVertexCount(ResourceManager* resourceManager) { return resourceManager->getVertexCount(modelId); }
    const int& getVertexCount() { return meshGL->vertexCount; }
    const int& getIndexCount(ResourceManager* resourceManager) { return resourceManager->getIndexCount(modelId); }
    const int& getIndexCount() { return meshGL->indexCount; }

};

class LightObject :public SceneObject {
    uint32_t lightId; // 光源
public:
    LightObject() {}
	LightObject(uint32_t lightIdt) : lightId(lightIdt) {}
    const Transform& getTransform() { return transform; }
    void setTransform(const Transform& t) { transform = t; }
    const uint32_t& getId() const { return lightId; }
    bool uploadData();
    void draw(RenderContext& rc, GLenum mode = GL_TRIANGLES, bool hasIndex = true);
};

//Scene存储的应该是modelObj和LightObj的索引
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
        lights.push_back(std::make_shared<LightObject>(light->getId()));
        return true;
    }
    bool addLightObject(std::shared_ptr<LightObject> light) {
        lights.push_back(light);
        return true;
    }
	const std::vector<std::shared_ptr<LightObject>>& getLights() const { return lights; }
	const std::vector<std::shared_ptr<ModelObject>>& getModels() const { return models; }

    int id;        // 场景唯一标识符
    std::string name;   // 场景名称
    std::string path;   // 场景名称
private:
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

    std::shared_ptr<Scene> getCurrentScene();
    std::shared_ptr<Scene> getScene(int id);
    //场景切换，切换到指定场景
	bool switchCurrentScene(int id);
    bool removeScene(int id);

    uint32_t loadDefaultScene();
    //从文件中加载场景
    uint32_t loadScene(const std::string& path);    
    bool uploadScene();

    uint32_t registerScene(std::shared_ptr<Scene> scene);
    
    int numScenes() const;
    bool SceneManager::setScene(uint32_t);

    void draw(uint32_t id);
    void draw();
};
