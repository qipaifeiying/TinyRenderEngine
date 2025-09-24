#pragma once
// 场景管理器，负责管理场景中的对象、光源和摄像机 CPU端数据管理

#include <string>
#include <memory>
#include <vector>
#include "ResourceManager/ResourceManager.h"
#include "Camera/Camera.h"

class Light {

};
class Transform {
public:
    glm::vec3 position;
    glm::quat rotation;
    glm::vec3 scale;
};

class SceneObject {
public:
    Transform transform;
    std::shared_ptr<Mesh> mesh;           // 引用 ResourceManager 的 Mesh
    std::shared_ptr<Material> material;   // 引用 ResourceManager 的 Material
};

class SceneManager {
public:
    // 添加 / 移除对象
    void addObject(const std::shared_ptr<SceneObject>& obj) {
        objects.push_back(obj);
    }

    void removeObject(const std::shared_ptr<SceneObject>& obj) {
        objects.erase(
            std::remove(objects.begin(), objects.end(), obj),
            objects.end()
        );
    }

    // 获取所有对象
    const std::vector<std::shared_ptr<SceneObject>>& getAllObjects() const {
        return objects;
    }

    // 获取主相机
    std::shared_ptr<Camera> getMainCamera() const {
        return mainCamera;
    }

    // 获取光源
    const std::vector<std::shared_ptr<Light>>& getLights() const {
        return lights;
    }

private:
    std::vector<std::shared_ptr<SceneObject>> objects;
    std::shared_ptr<Camera> mainCamera;
    std::vector<std::shared_ptr<Light>> lights;
};
