#pragma once
#include <string>
#include <cstdio>

#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>
#include <SDL3/SDL.h>
#include "glad/glad.h"
#include "Logger/Logger.h"

//#include "Logger/Logger.h"

class DisplayManager {
private:
	const int DEFAULT_WIDTH = 800;
	const int DEFAULT_HEIGHT = 600;
	const float ASPECT_RATIO = DEFAULT_WIDTH / DEFAULT_HEIGHT;
	const std::string DEFAULT_TITLE = "My Render Engine";
	const std::string glsl_version = "#version 450";

	//SDL窗口
	SDL_Window* mWindow;
	SDL_GLContext mContext;

	//启动SDL和OpenGL
	bool startSDL();
	bool startOpenGL();
	bool createWindow();
	/*
	1. SDL创建OpenGL上下文
	2. 初始化glad
	3. 打印一些OpenGL信息 (供应商, 渲染器, 版本)
	4. 设置一些GL上下文属性
	5. 设置 glViewport 和SDL window大小相同
	 */
	bool createGLContext();
	bool createImGuiContext();
public:
	DisplayManager() = default;
	~DisplayManager() = default;

	//启动和关闭显示器
	bool startUp();
	void shutDown();

	Uint32 getWindowId();

	//送显最终缓冲
	void bind();
	void clear();
	void swapDisplayBuffer();

};