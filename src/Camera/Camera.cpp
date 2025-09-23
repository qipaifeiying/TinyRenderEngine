#include "Camera.h"

Camera::Camera() {
    cameraPos = glm::vec3(0,0,3);
    worldUp = glm::vec3(0, 1, 0);
    cameraTarget = glm::vec3(0, 0, 0);
    fov = 45;
    aspect = 4.0f / 3.0f;
    nearClip = 0.1;
    farClip = 100.0;

    cameraFront = glm::normalize(cameraTarget - cameraPos);
    yaw = glm::degrees(glm::acos(cameraFront.x / cos(glm::radians(pitch))));
    pitch = glm::degrees(glm::asin(cameraFront.y));
    dirty = false;
    updateCamera();
}

glm::mat4 Camera::getPerspectiveMatrix() {
    if(dirty) {
        updateCamera();
        dirty = false;
	}
    return glm::perspective((float)glm::radians(fov), aspect, nearClip, 100.0f);
}
glm::mat4 Camera::getViewMatrix() {
    if (dirty) {
        updateCamera();
        dirty = false;
    }
    return glm::lookAt(cameraPos, cameraTarget, worldUp);
}

void Camera::setPosition(const glm::vec3& position) {
    cameraPos = position;
    dirty = true;
}

void Camera::updateCamera() {
    cameraFront.x = cos(glm::radians(pitch)) * cos(glm::radians(yaw));
    cameraFront.y = sin(glm::radians(pitch));
    cameraFront.z = cos(glm::radians(pitch)) * sin(glm::radians(yaw));
    cameraRight = glm::normalize(glm::cross(cameraFront, worldUp));
    cameraUp = glm::normalize(glm::cross(cameraRight, cameraFront));
	cameraTarget = cameraPos + cameraFront;
}
void Camera::init() {
    cameraPos = glm::vec3(0, 0, 3);
    worldUp = glm::vec3(0, 1, 0);
    cameraTarget = glm::vec3(0, 0, 0);
    fov = 45;
    aspect = 4.0f / 3.0f;
    nearClip = 0.1;
    farClip = 100.0;

    cameraFront = glm::normalize(cameraTarget - cameraPos);
    yaw = glm::degrees(glm::acos(cameraFront.x / cos(glm::radians(pitch))));
    pitch = glm::degrees(glm::asin(cameraFront.y));
    dirty = false;
    updateCamera();
}