#include "RenderEngine/RenderEngine.h"
RenderEngine::RenderEngine() {
	camera = std::make_shared<Camera>();
	inputManager = std::make_shared<InputManager>();
	displayManager = std::make_shared<DisplayManager>();
	sceneManager = std::make_shared<SceneManager>();
	resourceManager = std::make_shared<ResourceManager>(std::make_shared<CPUResourceManager>(), std::make_shared<GPUResourceManager>());
	renderManager = std::make_shared<RenderManager>(resourceManager.get(), camera.get());
	cameraController = std::make_shared<CameraController>(camera, inputManager);
}

//启动渲染引擎
bool RenderEngine::startUp() {
	//启动显示器
	displayManager->startUp();
	//创建默认场景
	sceneManager->createDefaultScene();
	//场景上传
	sceneManager->uploadScene();

	//创建ShaderProgram
	uint32_t s1 = resourceManager->loadShaderFromFile(ShaderType::VertexShader, std::string(PROJECT_ROOT_DIR) + "/shaders/basic.vs");
	uint32_t s2 = resourceManager->loadShaderFromFile(ShaderType::VertexShader, std::string(PROJECT_ROOT_DIR) + "/shaders/basic.fs");
	uint32_t spid = resourceManager->createShaderProgram();
	ShaderProgram* sp = resourceManager->getShaderProgram(spid);
	sp->attachShader(resourceManager->getShader(s1));
	sp->attachShader(resourceManager->getShader(s2));

	sp->link();
	//创建上下文
	RenderContext* renderContext = new RenderContext();
	renderContext->setShaderProgram(sp);
	renderContext->setCamera(camera.get());
	
	renderManager->setRenderContext(renderContext);

	return true;
}

//关闭渲染引擎
void RenderEngine::shutDown() {

}
//渲染
void RenderEngine::render() {
	auto scene = sceneManager->getCurrentScene();
	while (true) {
		renderManager->renderScene(*scene);
	}

}
