#include "CameraController.h"

bool CameraController::isKeyPressed(SDL_Scancode key, InputManager* inputManager) {
	auto keyState = inputManager->getKeyState();
	if (keyState.count(key)) {
		return keyState[key];
	}
	return false;
}

void CameraController::update(float deltaTime,InputManager* inputManager) {
	MouseState mouseState = inputManager->getMouseState();
	std::unordered_map<SDL_Scancode, bool> keyState = inputManager->getKeyState();
	// 鼠标左键旋转相机
	if (mouseState.mouseButtonStates.count(SDL_BUTTON_LEFT)&&mouseState.mouseButtonStates[SDL_BUTTON_LEFT]) {
		int xoffset = mouseState.xoffset;
		int yoffset = mouseState.yoffset;
		//std::cout << "xoffset:" << xoffset << ",yoffset:" << yoffset << std::endl;
		
		//旋转相机
		camera->setPitch(camera->getPitch() - yoffset * rotSensitivy);
		if (camera->getPitch() >= 90.0f) {
			camera->setPitch(89.9f);
		}
		if (camera->getPitch() <= -90.0f) {
			camera->setPitch(-89.9f);
		}

		camera->setYaw(glm::mod(camera->getYaw() + xoffset * rotSensitivy+180,360.0f)-180);
	}
	// wasd平移相机
	glm::vec3 move(0.0f);
	if(isKeyPressed(SDL_SCANCODE_W, inputManager)) {
		move+= camera->getFront() * moveSensitivity * deltaTime;
		LOG_DEBUG("W 按下,deltaTime为 {}", deltaTime);
	}
	if (isKeyPressed(SDL_SCANCODE_S, inputManager)) {
		move += camera->getFront() * -moveSensitivity * deltaTime;
		LOG_DEBUG("S 按下,deltaTime为 {}", deltaTime);
	}
	if (isKeyPressed(SDL_SCANCODE_D, inputManager)) {
		move += camera->getRight() * moveSensitivity * deltaTime;
		LOG_DEBUG("D 按下,deltaTime为 {}", deltaTime);

	}
	if (isKeyPressed(SDL_SCANCODE_A, inputManager)) {
		move += camera->getRight() * -moveSensitivity * deltaTime;
		LOG_DEBUG("A 按下,deltaTime为 {}",deltaTime);
	}
	if (isKeyPressed(SDL_SCANCODE_Q, inputManager)) {
		move += camera->getUp() * moveSensitivity * deltaTime;
		LOG_DEBUG("Q 按下,deltaTime为 {}", deltaTime);
	}
	if (isKeyPressed(SDL_SCANCODE_E, inputManager)) {
		move += camera->getUp() * -moveSensitivity * deltaTime;
		LOG_DEBUG("R 按下,deltaTime为 {}", deltaTime);
	}
	if (glm::length(move) > 0) {
		camera->setPosition(camera->getPosition() + move);
	}

}