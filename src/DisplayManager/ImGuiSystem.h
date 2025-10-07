// ImGuiManager.h
#pragma once
#include "SDL3/SDL.h"
#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_opengl3.h"
#include <string>

class ImGuiManager {
public:
    ImGuiManager() = default;
    ~ImGuiManager() { shutDown(); }

    // 初始化
    bool startUp(SDL_Window* window, SDL_GLContext glContext, const std::string& glslVersion = "#version 460") {
        mWindow = window;
        mGLContext = glContext;

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::StyleColorsDark();

        if (!ImGui_ImplSDL3_InitForOpenGL(window, glContext))
            return false;
        if (!ImGui_ImplOpenGL3_Init(glslVersion.c_str()))
            return false;

        return true;
    }

    // 每帧开始
    void newFrame() {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame(mWindow);
        ImGui::NewFrame();
    }

    // 绘制ImGui内容，这里可以写你自己的UI
    void drawDemoWindow() {
        ImGui::Begin("Demo Window");
        ImGui::Text("Hello, ImGui!");
        ImGui::End();
    }

    // 每帧渲染
    void render() {
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    // 清理
    void shutDown() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }

private:
    SDL_Window* mWindow = nullptr;
    SDL_GLContext mGLContext = nullptr;
};
