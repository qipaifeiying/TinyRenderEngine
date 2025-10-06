#pragma once
#include <vector>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Light.h"
#include "ResourceManager/ResourceManager.h"

//skyBox
class SkyBox {
public:
    uint32_t meshGLId;
    uint32_t cubemapId;
    uint32_t irradianceId;
    uint32_t prefilterEnvMapId;	//预滤波环境贴图
    uint32_t BRDFIntegrationMapId;	//BRDF积分贴图
    std::string dir;//立方体贴图纹理路径
};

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
    
    uint32_t modelId;  // 模型
    MeshGL* meshGL;
public:
    ModelObject(uint32_t meshIdt) : SceneObject(), modelId(meshIdt),meshGL(nullptr) { }
    ~ModelObject() {}
    const Transform& getTransform() const{ return transform; }
    void setTransform(const Transform& t) { transform = t; }
    const uint32_t& getId() const { return modelId; }
    const glm::mat4& getModelMatrix() { return transform.getModelMatrix(); }
};

class LightObject :public SceneObject {
    std::shared_ptr<Light> light;
public:
    LightObject() {}
	LightObject(std::shared_ptr<Light> lightt) : light(lightt) {}
    const Transform& getTransform() { return transform; }
    void setTransform(const Transform& t) { transform = t; }
    Light* getLight() { return light.get(); }
};