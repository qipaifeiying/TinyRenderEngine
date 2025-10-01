#include "RenderEngine/RenderEngine.h"
RenderEngine::RenderEngine() {
	Logger::Init();
	Logger::Get()->set_level(spdlog::level::info);
	camera = std::make_shared<Camera>();
	inputManager = std::make_shared<InputManager>();
	displayManager = std::make_shared<DisplayManager>();
	resourceManager = std::make_shared<ResourceManager>();
	sceneManager = std::make_shared<SceneManager>(resourceManager);
	renderManager = std::make_shared<RenderManager>(resourceManager.get(), camera.get());
	cameraController = std::make_shared<CameraController>(camera);
}

//启动渲染引擎
bool RenderEngine::startUp() {
	//启动显示器
	LOG_INFO("启动显示器");
	displayManager->startUp();
	//创建默认场景
	LOG_INFO("加载默认场景");
	sceneManager->loadDefaultScene();
	//场景上传
	LOG_INFO("数据上传GPU");
	sceneManager->uploadScene();
	//CheckGLError("uploadScene ");
	LOG_INFO("加载Shader");
	uint32_t s1 = resourceManager->loadShaderFromFile(ShaderType::VertexShader, std::string(PROJECT_ROOT_DIR) + "/shaders/texture.vs");
	if (s1 == UINT32_MAX) {
		exit(1);
	}
	uint32_t s2 = resourceManager->loadShaderFromFile(ShaderType::FragmentShader, std::string(PROJECT_ROOT_DIR) + "/shaders/texture.fs");
	if (s2 == UINT32_MAX) {
		exit(1);
	}

	LOG_INFO("链接ShaderProgram");
	uint32_t spid = resourceManager->createShaderProgram();
	ShaderProgram* sp = resourceManager->getShaderProgram(spid);

	sp->attachShader(resourceManager->getShader(s1));
	sp->attachShader(resourceManager->getShader(s2));

	if (!sp->link()) {
		exit(2);
	}
	//创建上下文
	LOG_INFO("创建上下文");

	RenderContext* renderContext = new RenderContext();
	renderContext->setShaderProgram(sp);
	renderContext->setCamera(camera.get());
	renderContext->setPrimitive(Primitive::LINE);
	
	renderManager->setRenderContext(renderContext);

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
	//glBindVertexArray(1);
	//CheckGLError("after bind vao");
	//GLint boundEBO = 0;
	//glGetIntegerv(GL_ELEMENT_ARRAY_BUFFER_BINDING, &boundEBO);
	//std::cout << "EBO bound in VAO " << 1 << " = " << boundEBO << std::endl;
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

		displayManager->clear();
		renderManager->renderScene(*scene);
		displayManager->swapDisplayBuffer();
		GLint boundEBO;
		glGetVertexArrayiv(1, GL_ELEMENT_ARRAY_BUFFER_BINDING, &boundEBO);

		inputManager->resetMouseOffset();
	}
}


//关闭渲染引擎
void RenderEngine::shutDown() {
}


