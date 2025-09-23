#pragma once

#include "Camera.h"
#include "InputManager.h"
#include <SDL3/SDL.h>
#include <memory>

class CameraController {
private:
	std::shared_ptr<ICamera> camera;
	std::shared_ptr<InputManager> inputManager;
	float rotSensitivy;			//旋转灵敏度
	float zoomSensitivy;		//鼠标滚轮灵敏度
	float moveSensitivity;		//平移灵敏度
public:
	CameraController() = delete;
	CameraController(std::shared_ptr<Camera> cam, std::shared_ptr<InputManager> inputMgr)
		: camera(cam), inputManager(inputMgr) {
		moveSensitivity = 0.01;
		rotSensitivy = 0.3;
		zoomSensitivy = 0.005;
	}
	void update(float deltaTime);
	bool isKeyPressed(SDL_Scancode key);
};