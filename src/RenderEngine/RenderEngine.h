#pragma once
#include "Camera/Camera.h"
#include "InputManager/InputManager.h"
#include "DisplayManager/DisplayManager.h"
#include "SceneManager/SceneManager.h"
#include "RenderManager/RenderManager.h"

class RenderEngine {
public:
	RenderEngine() = default;
	~RenderEngine() = default;
	//启动渲染引擎
	bool startUp();
	//关闭渲染引擎
	void shutDown();
	//渲染
	void render();
private:
	Camera camera;
	InputManager inputManager;
	DisplayManager displayManager;
	SceneManager sceneManager;
	RenderManager rendererManager; //渲染器管理器
};