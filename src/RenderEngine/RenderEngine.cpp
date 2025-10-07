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

	//加载场景
	LOG_INFO("加载场景");
	sceneManager->startUp();

	//设置渲染状态
	LOG_INFO("设置渲染状态");
	if (!renderManager->startUp()) {
		LOG_ERROR("renderManager startUp 失败");
		return false;
	}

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
			//imgui 处理输入
			ImGui_ImplSDL3_ProcessEvent(&event);
			
			if (event.type == SDL_EVENT_QUIT) {
				running = false;
				break;
			}
			if (!ImGui::GetIO().WantCaptureMouse) {
				inputManager->processEvent(event, windowId); // 只有没被ImGui占用才处理
			}
			//inputManager->processEvent(event,windowId);
		}
		if (inputManager->isKeyPressed(SDL_SCANCODE_ESCAPE)) {
			running = false;
		}

		cameraController->update(deltaTime, imgr);

		renderManager->renderScene(*scene);
		
		displayManager->drawGui(deltaTime);

		displayManager->swapDisplayBuffer();
	
		inputManager->resetMouseOffset();

	}
}


//关闭渲染引擎
void RenderEngine::shutDown() {
}
