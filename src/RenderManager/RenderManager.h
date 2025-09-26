#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"
#include "SceneManager/SceneManager.h"

class RenderPass {

};

class RenderPipeline {
	std::vector<RenderPass> passes;
};

class RenderManager {
public:
	RenderManager(std::shared_ptr<SceneManager> sceneMgr, std::shared_ptr<Camera> camerat,std::shared_ptr<ResourceManager> rsMgr);
	void renderScene();
	void renderScene(int id);
	void renderModel(ModelObject& modelObj);
private:
	void buildDrawCalls();
	Shader shader;
	std::shared_ptr<Camera> camera;
	int currentSceneIndex = -1;
	std::shared_ptr<Scene> currentScene;
	std::shared_ptr<SceneManager> sceneManager;
	std::shared_ptr<ResourceManager> resourceManager;

};
