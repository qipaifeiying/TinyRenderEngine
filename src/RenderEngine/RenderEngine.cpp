#include "RenderEngine/RenderEngine.h"
RenderEngine::RenderEngine() {
	camera = std::make_shared<Camera>();
	inputManager = std::make_shared<InputManager>();
	displayManager = std::make_shared<DisplayManager>();
	sceneManager = std::make_shared<SceneManager>();
	rendererManager = std::make_shared<RenderManager>(sceneManager);
	cameraController = std::make_shared<CameraController>(camera, inputManager);
	resourceManager = std::make_shared<ResourceManager>();
}

//启动渲染引擎
bool RenderEngine::startUp() {
	//启动显示器
	displayManager->startUp();

	//加载资源
	uint32_t id = resourceManager->loadMesh(std::string(PROJECT_ROOT_DIR)+"\\resources\\DamagedHelmet\\DamagedHelmet.gltf");


	//创建场景
	std::shared_ptr<Scene> scene = std::make_shared<Scene>();
	
	std::vector<std::shared_ptr<LightObject>> lights;

	std::vector<std::shared_ptr<ModelObject>> models;

	////添加模型
	//scene->addMesh(id);
	////添加场景
	//sceneManager->addScene(scene);
	

	//创建相机控制器
	//创建渲染器管理器
	return true;
}

//关闭渲染引擎
void RenderEngine::shutDown() {

}
//渲染
void RenderEngine::render() {

}