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
            break;
        case SDL_EVENT_KEY_UP:
            if (hasFocus) keyState[e.key.scancode] = false;
            break;
        case SDL_EVENT_MOUSE_MOTION:
            if (hasFocus) {
                mouseState.x = e.motion.x;
                mouseState.y = e.motion.y;
                mouseState.xoffset = e.motion.xrel;
                mouseState.yoffset = e.motion.yrel;
            }

            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            mouseState.mouseButtonStates[e.button.button] = true;
            break;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            mouseState.mouseButtonStates[e.button.button] = false;
            break;
        }
}
void InputManager::clearStates() {
    keyState.clear();
    mouseState.mouseButtonStates.clear();
}