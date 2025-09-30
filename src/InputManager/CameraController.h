#pragma once
// 摄像机控制器，处理用户输入以控制摄像机移动和旋转

#include <SDL3/SDL.h>
#include <memory>

#include "Camera/Camera.h"
#include "InputManager/InputManager.h"

class CameraController {
private:
	std::shared_ptr<ICamera> camera;
	float rotSensitivy;			//旋转灵敏度
	float zoomSensitivy;		//鼠标滚轮灵敏度
	float moveSensitivity;		//平移灵敏度
public:
	CameraController() = delete;
	CameraController(std::shared_ptr<Camera> cam)
		: camera(cam) {
		moveSensitivity = 1;
		rotSensitivy = 0.1;
		zoomSensitivy = 1;
	}
	void update(float deltaTime,InputManager* imgr);
	bool isKeyPressed(SDL_Scancode key, InputManager* inputManager);
};