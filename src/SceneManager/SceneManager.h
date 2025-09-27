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
	Transform() : position(0.0f), rotation(1.0f, 0.0f, 0.0f, 0.0f), scale(1.0f),dirty(false) {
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

class Model {

    std::vector<uint32_t> meshIds;          // 引用 ResourceManager 的 Mesh
    std::vector<uint32_t> textureIds;       // 引用 ResourceManager 的 Texture
    std::vector<uint32_t> materialIds;      // 引用 ResourceManager 的 Material
	
public:
    uint32_t id;                            // 唯一标识符
    std::string name;					    // 模型名称
    std::string path;                       // 模型路径
    Model(std::vector<uint32_t> meshIdst, std::vector<uint32_t> textureIdst, std::vector<uint32_t> materialIdst):
    meshIds(meshIdst),textureIds(textureIdst),materialIds(materialIdst),id(-1) {}
    Model():id(-1),name(""),path("") {}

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
    virtual bool uploadData() = 0;
    virtual void draw(RenderContext& rc, GLenum mode = GL_TRIANGLES, bool hasIndex = true) = 0;
};

class ModelObject : public SceneObject {
    
    uint32_t meshId; // 模型
    std::shared_ptr<ResourceManager> resourceManager;
    const MeshGL* meshGL;
public:
    ModelObject() {}
    ModelObject(uint32_t meshIdt): SceneObject(),meshId(meshIdt) {}
    ~ModelObject() {}
    const Transform& getTransform() const{ return transform; }
    void setTransform(const Transform& t) { transform = t; }
    const uint32_t& getId() const { return meshId; }
    const glm::mat4& getModelMatrix() { return transform.getModelMatrix(); }
    const int& getVertexCount() { return resourceManager->getVertexCount(meshId); }
    const int& getIndexCount() { return resourceManager->getIndexCount(meshId); }
    void bindMesh();
    void unBindMesh();
    bool uploadData();
    void draw(RenderContext& rc,GLenum mode = GL_TRIANGLES,bool hasIndex=true);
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

class Scene {
public:
	Scene(std::vector<std::shared_ptr<LightObject>> lightst, std::vector<std::shared_ptr<ModelObject>> modelst) :
        lights(lightst), models(modelst),id(-1),name(""),path("") {}
	Scene():id(-1), name(""), path("") {}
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
        lights.push_back(std::make_shared<LightObject>(light->getId()));
        return true;
    }
    bool addModel(std::shared_ptr<Model> model) {
        models.push_back(std::make_shared<ModelObject>(model->id));
        return true;
    }
	const std::vector<std::shared_ptr<LightObject>>& getLights() const { return lights; }
	const std::vector<std::shared_ptr<ModelObject>>& getModels() const { return models; }
    void draw(RenderContext& rc,Camera& camera);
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
	std::set<std::string> scenePathSet;     // 使用path确保唯一性
	std::unordered_map<uint32_t, std::shared_ptr<Scene>> scenes; // 场景ID到场景的映射
	std::shared_ptr<ResourceManager> resourceManager;
public:

	SceneManager(std::shared_ptr<ResourceManager> resMgr) : resourceManager(resMgr), nextId(0), currentSceneId(-1) {}
    SceneManager() :SceneManager(std::make_shared<ResourceManager>()) {};

    std::shared_ptr<Scene> getCurrentScene();
    std::shared_ptr<Scene> getScene(int id);
    //场景切换，切换到指定场景
	bool switchCurrentScene(int id);
    bool removeScene(int id);

    uint32_t createScene();
    //从文件中加载场景
    uint32_t loadScene(const std::string& path);
    bool uploadScene();

    uint32_t registerScene(std::shared_ptr<Scene> scene);
    
    int numScenes() const;
    void draw(uint32_t id);
    void draw();
};
