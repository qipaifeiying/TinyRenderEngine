#include "RenderEngine/RenderEngine.h"
RenderEngine::RenderEngine() {
	camera = std::make_shared<Camera>();
	inputManager = std::make_shared<InputManager>();
	displayManager = std::make_shared<DisplayManager>();
	sceneManager = std::make_shared<SceneManager>();
	resourceManager = std::make_shared<ResourceManager>(std::make_shared<CPUResourceManager>(), std::make_shared<GPUResourceManager>());
	rendererManager = std::make_shared<RenderManager>(sceneManager,camera,resourceManager);
	cameraController = std::make_shared<CameraController>(camera, inputManager);
}

//启动渲染引擎
bool RenderEngine::startUp() {
	//启动显示器
	displayManager->startUp();
	//
	sceneManager->createScene();
	sceneManager->uploadScene();


	//创建渲染器管理器
	
	
	return true;
}

//关闭渲染引擎
void RenderEngine::shutDown() {

}
//渲染
void RenderEngine::render() {
	while (true) {
		rendererManager->renderScene();

	}
	
}