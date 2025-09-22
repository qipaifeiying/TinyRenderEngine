#include "Camera.h"

Camera::Camera() {
    cameraPos = glm::vec3(0,0,3);
    worldUp = glm::vec3(0, 1, 0);
    cameraTarget = glm::vec3(0, 0, 0);
    
    moveSensitivity = 0.01;
    rotSensitivy = 0.3;
    zoomSensitivy = 0.005;
    fov = 45;

    cameraFront = glm::normalize(cameraTarget - cameraPos);
    yaw = 90.0;
    pitch = 0;
    cameraDir = -cameraFront;
    cameraRight = glm::normalize(glm::cross(worldUp, cameraDir));
    cameraUp = glm::normalize(glm::cross(cameraDir, cameraRight));
    lastCamUp = cameraUp;
}
float Camera::getPitch(glm::vec3 front) {
    return glm::degrees(glm::asin(front.y));
}
float Camera::getYaw(glm::vec3 front, float pitch) {
    return glm::degrees(glm::acos(front.x / cos(glm::radians(pitch))));
}
void Camera::init() {
    cameraPos = glm::vec3(0, 0, 3);
    worldUp = glm::vec3(0, 1, 0);
    cameraTarget = glm::vec3(0, 0, 0);
    updateCamera();
}

void Camera::process_cursor_move(float xoffset, float yoffset)
{
    pitch -= yoffset * rotSensitivy;
    if (yaw > 360) {
        yaw -= 360;
    }
    if (yaw < -360) {
        yaw += 360;
    }
    if (pitch >= 90) {
        pitch = 89;
    }
    if (pitch < -360) {
        pitch += 360;
    }
    
    yaw += worldUp.y * xoffset * rotSensitivy;

    float length = glm::length(cameraPos);
    cameraPos.x = cos(glm::radians(pitch)) * cos(glm::radians(yaw)) * length;
    cameraPos.y = sin(glm::radians(pitch)) * length;
    cameraPos.z = cos(glm::radians(pitch)) * sin(glm::radians(yaw)) * length;

    updateCamera();
}
void Camera::process_scroll(float yoffset) {
    glm::vec3 offset = (float)yoffset * zoomSensitivy * cameraFront;
    cameraPos += offset;
    cameraTarget += offset;
    updateCamera();
}

glm::mat4 Camera::get_view_matrix() {
    glm::mat4 view;
    view = glm::lookAt(cameraPos, cameraTarget, worldUp);
    return view;
}
void Camera::updateCamera() {
    cameraFront = glm::normalize(cameraTarget - cameraPos);
    cameraDir = -cameraFront;
    cameraRight = glm::normalize(glm::cross(worldUp, cameraDir));
    
    cameraUp = glm::normalize(glm::cross(cameraDir, cameraRight));
    //如果相机上向量与上次相机上向量的夹角大于90度说明相机上向量发生了翻转
    if (glm::dot(lastCamUp, cameraUp)<0) {
        worldUp = -worldUp;
        cameraUp = -cameraUp;
    }
    lastCamUp = cameraUp;
}
//void Camera::move(float xoffset, float yoffset) {
//    glm::vec3 deltax = -xoffset * cameraRight * sensitivity;
//    glm::vec3 deltay = -yoffset * cameraUp * sensitivity;
//    cameraPos += (deltax + deltay);
//    cameraTarget += (deltax + deltay);
//    updateCamera();
//}