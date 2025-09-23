#include "CameraController.h"

bool CameraController::isKeyPressed(SDL_Scancode key) {
	auto keyState = inputManager->getKeyState();
	if (keyState.count(key)) {
		return keyState[key];
	}
	return false;
}
void CameraController::update(float deltaTime) {
	MouseState mouseState = inputManager->getMouseState();
	std::unordered_map<SDL_Scancode, bool> keyState = inputManager->getKeyState();
	// 鼠标左键旋转相机
	if (mouseState.mouseButtonStates.count(SDL_BUTTON_LEFT)&&mouseState.mouseButtonStates[SDL_BUTTON_LEFT]) {
		float xoffset = mouseState.xoffset;
		float yoffset = mouseState.yoffset;
		//std::cout << "xoffset:" << xoffset << ",yoffset:" << yoffset << std::endl;
		
		//旋转相机
		camera->setPitch(camera->getPitch() - yoffset * rotSensitivy);
		if (camera->getPitch() >= 90.0f) {
			camera->setPitch(90.0f);
		}
		if (camera->getYaw() <= -90.0f) {
			camera->setYaw(-90.0f);
		}

		camera->setYaw(glm::mod(camera->getPitch() + xoffset * rotSensitivy,360.0f));
	}
	// wasd平移相机
	glm::vec3 move(0.0f);
	if(isKeyPressed(SDL_SCANCODE_W)) {
		move+= camera->getFront() * moveSensitivity * deltaTime;
	}
	if (isKeyPressed(SDL_SCANCODE_S)) {
		move += camera->getFront() * -moveSensitivity * deltaTime;
	}
	if (isKeyPressed(SDL_SCANCODE_D)) {
		move += camera->getRight() * moveSensitivity * deltaTime;
	}
	if (isKeyPressed(SDL_SCANCODE_A)) {
		move += camera->getRight() * -moveSensitivity * deltaTime;
	}
	camera->setPosition(camera->getPosition() + move);

}