#pragma once
#include "InputType.h"
#include <SDL3/SDL.h>
#include <unordered_map>
#include "Logger/Logger.h"
#include "RHI/RHI.h"

class InputManager {
private:
    //Uint32 windowID;        // 需要关注的窗口
	MouseState mouseState;  // 鼠标状态
	std::unordered_map<SDL_Scancode, bool> keyState; // 键盘状态
	bool hasFocus;			// 窗口是否有焦点
	RHI* rhi;
public:
	InputManager(RHI* r) :rhi(r),hasFocus(false) {}
	//记录键鼠状态和事件
    void processEvent(const SDL_Event& e,Uint32 windowID);
    //清空状态
    void clearStates();

	//获取key状态
	MouseState getMouseState() const { return mouseState; }
	void InputManager::resetMouseOffset();

	//获取鼠标状态
    std::unordered_map<SDL_Scancode, bool> getKeyState() const { return keyState; }

	//查询状态
	bool isKeyPressed(SDL_Scancode key);
};