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

class MeshObject {
public:
    Transform transform;
    std::shared_ptr<Mesh> mesh;           // 引用 ResourceManager 的 Mesh
    std::shared_ptr<Material> material;   // 引用 ResourceManager 的 Material
	
    MeshObject(const std::shared_ptr<Mesh>& m, const std::shared_ptr<Material>& mat): transform(),mesh(m), material(mat) {}
    MeshObject(const std::shared_ptr<Mesh>& m): MeshObject(m,nullptr) {}
    MeshObject():MeshObject (nullptr,nullptr){}
};

class LightObject {
    Transform transform;
	std::shared_ptr<Light> light; // 光源
};

class Scene {
public:
	Scene(int id, const std::string& sceneName) : sceneID(id), name(sceneName) {}
	Scene() : Scene(0,"defaultScene") {}
	~Scene() {}
    // 添加 / 移除对象
    void addMesh(const std::shared_ptr<MeshObject>& obj) {
        meshes.push_back(obj);
    }
	// 删除指定对象，如果存在
    void removeMesh(const std::shared_ptr<MeshObject>& obj) {
        auto it = std::find(meshes.begin(), meshes.end(), obj);
        if (it != meshes.end()) {
            meshes.erase(it);
        }
    }

    // 获取所有对象
    const std::vector<std::shared_ptr<MeshObject>>& getAllObjects() const {
        return meshes;
    }

    // 获取光源
    const std::vector<std::shared_ptr<LightObject>>& getLights() const {
        return lights;
    }
    bool addLight(const std::shared_ptr<LightObject>& light) {
        lights.push_back(light);
        return true;
    }
	int getID() const { return sceneID; }
    std::string getName() const { return name; }
	void setID(int id) { sceneID = id; }
	void setName(const std::string& sceneName) { name = sceneName; }

private:
    //确保无重复对象
    std::vector<std::shared_ptr<MeshObject>> meshes;
    std::vector<std::shared_ptr<LightObject>> lights;
	int sceneID;        // 场景唯一标识符
	std::string name;   // 场景名称
};

class SceneManager {
	std::vector<std::shared_ptr<Scene>> scenes;
	std::unordered_map<std::string, int> sceneObjectMap; // 场景ID到对象ID的映射

	int currentSceneIndex;
public:
    SceneManager() { currentSceneIndex = 0; }
	std::shared_ptr<Scene> getCurrentScene() { 
        if(currentSceneIndex<0 || currentSceneIndex>=scenes.size()) {
            return nullptr;
		}
        return scenes[currentSceneIndex]; 
    }
    std::shared_ptr<Scene> getScene(int id) {
        if (id < 0 || id >= scenes.size()) {
            return nullptr;
        }
        return scenes[id];
    }
	int numScenes() const { return scenes.size(); }
    bool addScene(std::shared_ptr<Scene> scene) {
        std::string name=scene->getName();
        if (sceneObjectMap.count(name)) {
			std::cerr << "Scene with name " << name << " already exists." << std::endl;
            return false;
        }
        else {
            scenes.push_back(scene);
            scenes[sceneObjectMap[name]]->setID(scenes.size() - 1);
            return true;
        }
    }
};
