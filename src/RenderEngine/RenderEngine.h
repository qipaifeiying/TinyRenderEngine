#pragma once
/* 主程序
* 提供渲染和交互的接口
*/
#include "Camera/Camera.h"
#include "InputManager/InputManager.h"
#include "DisplayManager/DisplayManager.h"
#include "SceneManager/SceneManager.h"
#include "RenderManager/RenderManager.h"
#include "CameraController.h"
#include "Logger/Logger.h"
#include "RHI/RHI.h"

class RenderEngine {
public:
	RenderEngine();
	~RenderEngine() = default;
	//启动渲染引擎
	bool startUp();
	//关闭渲染引擎
	void shutDown();
	//渲染
	void render();
private:
	std::shared_ptr<Camera> camera;
	std::shared_ptr<InputManager> inputManager;
	std::shared_ptr<DisplayManager> displayManager;
	std::shared_ptr<SceneManager> sceneManager;
	std::shared_ptr<RenderManager> renderManager; //渲染器管理器
	std::shared_ptr<CameraController> cameraController;
	std::shared_ptr<ResourceManager> resourceManager;
	std::shared_ptr<RHI> rhi;
};