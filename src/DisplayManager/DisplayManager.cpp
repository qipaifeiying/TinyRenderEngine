#include"DisplayManager.h"

bool DisplayManager::startUp() {
    if (!startSDL()) {
        return false;
    }

    if (!startOpenGL()) {
        return false;
    }

    if (!createWindow()) {
        return false;
    }

    if (!createGLContext()) {
        return false;
    }

    if (!createImGuiContext()) {
        return false;
    }

    return true;
}
void DisplayManager::shutDown() {
    ImGui::EndFrame();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_GL_DestroyContext(mContext);

    SDL_DestroyWindow(mWindow);
    mWindow = nullptr;

    SDL_Quit();
}
//将绘制的缓冲与窗口进行交换
//并初始化一个新的ImGui帧
void DisplayManager::swapDisplayBuffer() {

    ImGui::EndFrame();  // 结束当前 ImGui 帧的录制
    ImGui::Render();    // 将 “录制” 好的 ImGui 界面数据转换为相应API的可渲染的绘制指令（如顶点、纹理、着色器参数等）。
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());// 调用 ImGui 的 OpenGL 后端，执行实际的 GUI 渲染。

	// 交换缓冲区，将渲染好的图像显示到屏幕上
    SDL_GL_SwapWindow(mWindow);

	// 为下一帧做准备，开始一个新的 ImGui 帧
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();

    ImGui::NewFrame();
}

//SDL启动
bool DisplayManager::startSDL() {
	// 初始化 SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        LOG_ERROR("Failed to initialize SDL3. Error: {}\n", SDL_GetError());
        //Logger::Get()->error("Failed to initialize SDL3. Error: {}\n", SDL_GetError());
        //printf("Failed to initialize SDL3. Error: %s\n", SDL_GetError());
        return  false;
    }
    return true;
}
// OpenGL启动
bool DisplayManager::startOpenGL() {
    if (!SDL_GL_LoadLibrary(NULL)) {
        LOG_ERROR("Failed to initialize OpenGL. Error: {}\n", SDL_GetError());
        //Logger::Get()->error("Failed to initialize OpenGL. Error: {}\n", SDL_GetError());

        //printf("Failed to initialize OpenGL. Error: %s\n", SDL_GetError());
        return false;
    }
    // 设置 OpenGL 属性
    SDL_GL_SetAttribute(SDL_GL_ACCELERATED_VISUAL, 1); // 启用硬件加速
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4); // OpenGL 4.x
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);

    // 配置 RGB 各 8 位 + Alpha 8 位（共 32 位颜色）
    //SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    //SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    //SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);

    // 设置 OpenGL 颜色缓冲区中 Alpha 通道（透明度通道）的位数。
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
    // 启用 OpenGL 帧缓冲区的 sRGB 色彩空间支持，用于自动处理色彩校正。
    SDL_GL_SetAttribute(SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 1);
    return true;
}

bool DisplayManager::createWindow() {
    mWindow = SDL_CreateWindow(DEFAULT_TITLE.c_str(),
        DEFAULT_WIDTH, DEFAULT_HEIGHT, 
        SDL_WINDOW_OPENGL|SDL_WINDOW_MOUSE_FOCUS|SDL_WINDOW_RESIZABLE
        |SDL_WINDOW_INPUT_FOCUS|SDL_WINDOW_MOUSE_FOCUS|SDL_WINDOW_MOUSE_CAPTURE);

	//窗口居中
	SDL_SetWindowPosition(mWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);


    if (mWindow == nullptr) {
        printf("Could not create window. Error: %s\n", SDL_GetError());
        return false;
    }
    return true;
}
Uint32 DisplayManager::getWindowId() {
    return SDL_GetWindowID(mWindow);
}

bool DisplayManager::createGLContext() {
    mContext = SDL_GL_CreateContext(mWindow);
    if (mContext == nullptr) {
        printf("Could not create OpenGL context. Error: %s\n", SDL_GetError());
        return false;
    }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        printf("GLAD could not load SDL Context.\n");
        return false;
    }

    //打印一些硬件信息
    printf("Vendor:   %s\n", glGetString(GL_VENDOR));
    printf("Renderer: %s\n", glGetString(GL_RENDERER));
    printf("Version:  %s\n", glGetString(GL_VERSION));

	//初始化一些GL属性
	SDL_GL_SetSwapInterval(0);              //禁用垂直同步
	glEnable(GL_CULL_FACE);                 //启用面剔除
	glEnable(GL_MULTISAMPLE);               //启用多重采样抗锯齿
	glEnable(GL_FRAMEBUFFER_SRGB);          //启用sRGB，带有gamma校正
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS); //启用无缝立方体贴图

	//将glViewport设置为和SDL window一样大
    int w, h;
    SDL_GetWindowSize(mWindow, &w, &h);
    glViewport(0, 0, w, h);
    return true;
}
bool DisplayManager::createImGuiContext() {
	//创建ImGui上下文，因为ImGui内部通过全局默认上下文进行工作，所以不需要保存这个指针
    ImGuiContext* mGuiContext = ImGui::CreateContext();
    if (mGuiContext == nullptr) {
        printf("Could not load IMGUI context!\n");
        return false;
    }

	//初始化ImGui SDL3和OpenGL3后端
    ImGui_ImplSDL3_InitForOpenGL(mWindow, mContext);
    ImGui_ImplOpenGL3_Init(glsl_version.c_str());

	//设置ImGui第一帧
	//设置ImGui风格
    ImGui::StyleColorsDark();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    return true;
}
//RenderSettings 可能的渲染参数
//void DisplayManager::drawGui(float deltaTime, RenderSettings& settings)
//{
//     窗口标志：可拖动、自动调整大小
//    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize;
//
//     主控制窗口
//    ImGui::Begin("Render Control", nullptr, window_flags);
//
//     --- 折叠面板：性能统计 ---
//    if (ImGui::CollapsingHeader("Performance", ImGuiTreeNodeFlags_DefaultOpen))
//    {
//        float fps = 1.0f / deltaTime;
//        ImGui::Text("FPS: %.1f", fps);
//        ImGui::Text("Frame Time: %.3f ms", deltaTime * 1000.0f);
//    }
//
//     --- 折叠面板：渲染参数 ---
//    if (ImGui::CollapsingHeader("Render Settings", ImGuiTreeNodeFlags_DefaultOpen))
//    {
//        ImGui::SliderFloat("Exposure", &settings.exposure, 0.0f, 5.0f);
//        ImGui::SliderFloat("Gamma", &settings.gamma, 0.1f, 3.0f);
//        ImGui::Checkbox("Enable Shadows", &settings.enableShadows);
//        ImGui::ColorEdit3("Background Color", &settings.backgroundColor[0]);
//    }
//    
//     --- 折叠面板：信息提示 ---
//    if (ImGui::CollapsingHeader("Info / Log"))
//    {
//        for (const auto& msg : infoMessages)
//        {
//            ImGui::TextWrapped("%s", msg.c_str());
//        }
//    }
//
//    ImGui::End();
//}

void DisplayManager::drawGui(float deltaTime)
{
     //窗口标志：可拖动
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoCollapse;

     //主控制窗口
    ImGui::Begin("Render Control", nullptr, window_flags);

     //--- 折叠面板：性能统计 ---
    if (ImGui::CollapsingHeader("Performance", ImGuiTreeNodeFlags_DefaultOpen))
    {
        //float fps = 1.0f / deltaTime;
        static float fps = 0.0f;
        static float timer = 0.0f;
        timer += deltaTime;
        if (timer >= 0.5) {
            fps = 1.0 / deltaTime;
            timer = 0;
        }
        
        ImGui::Text("FPS: %.1f", fps);
        //ImGui::Text("Frame Time: %.3f ms", deltaTime * 1000.0f);
    }

    // --- 折叠面板：渲染参数 ---
    //if (ImGui::CollapsingHeader("Render Settings", ImGuiTreeNodeFlags_DefaultOpen))
    //{
    //    ImGui::SliderFloat("Exposure", &settings.exposure, 0.0f, 5.0f);
    //    ImGui::SliderFloat("Gamma", &settings.gamma, 0.1f, 3.0f);
    //    ImGui::Checkbox("Enable Shadows", &settings.enableShadows);
    //    ImGui::ColorEdit3("Background Color", &settings.backgroundColor[0]);
    //}
    
     //--- 折叠面板：信息提示 ---
    std::vector<std::string> infoMessages{ "WASDQE control camera","Hold down the left mouse button and drag to move the view." };

    if (ImGui::CollapsingHeader("Info / Log"))
    {
        for (const auto& msg : infoMessages)
        {
            ImGui::TextWrapped("%s", msg.c_str());
        }
    }

    ImGui::End();
}