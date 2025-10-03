#include "RenderEngine/RenderEngine.h"
RenderEngine::RenderEngine() {
	Logger::Init();
	Logger::Get()->set_level(spdlog::level::trace);
	camera = std::make_shared<Camera>();
	rhi = std::make_shared<RHI>();
	inputManager = std::make_shared<InputManager>(rhi.get());
	displayManager = std::make_shared<DisplayManager>();
	resourceManager = std::make_shared<ResourceManager>();
	sceneManager = std::make_shared<SceneManager>(resourceManager);

	renderManager = std::make_shared<RenderManager>(resourceManager.get(),camera.get());
	cameraController = std::make_shared<CameraController>(camera);
}

//启动渲染引擎
bool RenderEngine::startUp() {
	//启动显示器
	LOG_INFO("启动显示器");
	displayManager->startUp();
	//创建默认场景
	LOG_INFO("加载场景");
	sceneManager->loadModel(std::string(PROJECT_ROOT_DIR) + "\\resources\\DamagedHelmet\\DamagedHelmet.gltf");
	LOG_INFO("设置默认灯光");
	sceneManager->setDefaultLight();

	//场景上传
	LOG_INFO("数据上传GPU");
	sceneManager->uploadScene();
	//CheckGLError("uploadScene ");

	renderManager->startUp();

	return true;
}

//渲染
void RenderEngine::render() {
	LOG_INFO("RenderEngine:: 开始渲染");
	auto scene = sceneManager->getCurrentScene();
	SDL_Event event;
	bool running = true;
	Uint32 windowId = displayManager->getWindowId();

	//Uint64 SDL_GetTicks(void);         // 返回自 SDL_Init() 以来的毫秒数
	//Uint64 SDL_GetPerformanceCounter(void);  // 高精度计数器当前值
	InputManager* imgr = inputManager.get();
	Uint64 last = SDL_GetPerformanceCounter();
	
	glEnable(GL_DEPTH_TEST);

	while (running) {

		Uint64 now = SDL_GetPerformanceCounter();
		double deltaTime = (double)(now - last) / SDL_GetPerformanceFrequency();
		last = now;

		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				running = false;
				break;
			}
			inputManager->processEvent(event,windowId);
		}
		if (inputManager->isKeyPressed(SDL_SCANCODE_ESCAPE)) {
			running = false;
		}

		cameraController->update(deltaTime, imgr);

		renderManager->renderScene(*scene);
		
		displayManager->swapDisplayBuffer();
	
		inputManager->resetMouseOffset();

	}
}


//关闭渲染引擎
void RenderEngine::shutDown() {
}
