#include "Camera.h"

Camera::Camera() {
	originCameraPos = glm::vec3(0, 3, 1);
	originCameraTarget = glm::vec3(0, 0, 0);
    worldUp = glm::vec3(0, 1, 0);
    init();
}
Camera::Camera(glm::vec3 pos,glm::vec3 target) {
    originCameraPos = pos;
    originCameraTarget = target;
    worldUp = glm::vec3(0, 1, 0);
    init();
}
const glm::mat4& Camera::getPerspectiveMatrix() {
    if(dirty) {
        updateCamera();
	}
    return projectionMatrix;
}
const glm::mat4& Camera::getViewMatrix() {
    if (dirty) {
        updateCamera();
    }
    return viewMatrix;
}

void Camera::setPosition(const glm::vec3& position) {
    cameraPos = position;
    dirty = true;
}

void Camera::updateCamera() {
    cameraFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront.y = sin(glm::radians(pitch));
    cameraFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch)) ;
    cameraRight = glm::normalize(glm::cross(cameraFront, worldUp));
    //cameraUp = glm::normalize(glm::cross(cameraRight, cameraFront));
	cameraTarget = cameraPos + cameraFront;
    cameraUp = glm::normalize(glm::cross(cameraRight, cameraFront));
    viewMatrix = glm::lookAt(cameraPos, cameraTarget, worldUp);
    projectionMatrix = glm::perspective((float)glm::radians(fov), aspect, nearClip, farClip);
    dirty = false;
    LOG_DEBUG("Camera Position: ({},{},{})", cameraPos.x, cameraPos.y, cameraPos.z);
}
void Camera::init() {
    cameraPos = originCameraPos;
    cameraTarget = originCameraTarget;
    fov = 45;
    aspect = 4.0f / 3.0f;
    nearClip = 0.1;
    farClip = 100.0;

    cameraFront = glm::normalize(cameraTarget - cameraPos);
    pitch = glm::degrees(glm::asin(cameraFront.y));
    yaw = glm::degrees(glm::atan(cameraFront.z, cameraFront.x));

    viewMatrix = glm::lookAt(cameraPos, cameraTarget, worldUp);
    projectionMatrix = glm::perspective((float)glm::radians(fov), aspect, nearClip, farClip);
    updateCamera();
}
