#include "InputManager.h"
void InputManager::processEvent(const SDL_Event& e,Uint32 windowID) {
    switch (e.type) {
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            if (e.window.windowID == windowID) {
				hasFocus = true;
            }
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            if (e.window.windowID == windowID) {
                hasFocus = false;
            }
            break;
        case SDL_EVENT_KEY_DOWN:
            if (hasFocus) keyState[e.key.scancode] = true;
            LOG_TRACE("键盘按下");
            break;
        case SDL_EVENT_KEY_UP:
            if (hasFocus) keyState[e.key.scancode] = false;
            LOG_TRACE("键盘抬起");
            break;
        case SDL_EVENT_MOUSE_MOTION:
            
            if (hasFocus) {
                mouseState.x = e.motion.x;
                mouseState.y = e.motion.y;
                mouseState.xoffset = e.motion.xrel;
                mouseState.yoffset = e.motion.yrel;
                LOG_TRACE("鼠标移动,moseState.x:{},mouseState.y:{},mouseState.xoffset:{},mouseState.yoffset:{}", 
                    mouseState.x, mouseState.y, mouseState.xoffset, mouseState.yoffset);
            }
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            LOG_TRACE("鼠标按键按下");
            mouseState.mouseButtonStates[e.button.button] = true;
            break;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            LOG_TRACE("鼠标按键松开");
            mouseState.mouseButtonStates[e.button.button] = false;
            break;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            LOG_TRACE("窗口大小变化");
            int w = e.window.data1;
            int h = e.window.data2;
            rhi->Viewport(0, 0, w, h);
            //glViewport(0, 0, w, h);
            break;
        }
}
void InputManager::resetMouseOffset() {
    mouseState.xoffset = 0;
    mouseState.yoffset = 0;
}
bool InputManager::isKeyPressed(SDL_Scancode key) {
    return keyState[key];
}

void InputManager::clearStates() {
    keyState.clear();
    mouseState.mouseButtonStates.clear();
    mouseState.xoffset = 0;
    mouseState.yoffset = 0;
}