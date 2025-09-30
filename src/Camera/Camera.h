#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <set>
#include <string>
#include "Logger/Logger.h"
//相机接口
class ICamera {
public:
	//获取观察矩阵
	virtual glm::mat4 getViewMatrix() = 0;
	//获取投影矩阵
	virtual glm::mat4 getPerspectiveMatrix() = 0;
	//设置相机位置
	virtual void setPosition(const glm::vec3& position) = 0;
	//获取相机位置
	virtual const glm::vec3& getPosition() = 0;
	//获取相机前方向
	virtual const glm::vec3& getFront() = 0;
	//获取相机右方向
	virtual const glm::vec3& getRight() = 0;
	//获取相机上方向
	virtual const glm::vec3& getUp() = 0;
	//获取俯仰角
	virtual float getPitch()=0;
	//获取偏航角
	virtual float getYaw()=0;
	//设置俯仰角
	virtual void setPitch(const float& p)=0;
	//设置偏航角
	virtual void setYaw(const float& y)=0;

};

class Camera:public ICamera{
private:
	glm::vec3 originCameraPos;		//初始相机位置
	glm::vec3 originCameraTarget;	//初始相机注视点
	//相机参数
	glm::vec3 cameraPos;		//相机位置
	glm::vec3 cameraTarget;		//相机注视点
	glm::vec3 cameraFront;		//相机面向的方向	单位向量
	//glm::vec3 cameraUp;			//相机上向量		单位向量
	glm::vec3 cameraRight;		//相机右向量		单位向量
	glm::vec3 cameraUp;			//相机上向量		单位向量
	glm::vec3 worldUp;			//世界坐标上向量	单位向量
	glm::mat4 viewMatrix;		//观察矩阵
	glm::mat4 projectionMatrix; //投影矩阵
	float fov;					//相机视野
	float pitch;				//俯仰角
	float yaw;					//偏航角
	float nearClip, farClip;	//近平面远平面
	float aspect;				//宽高比
	bool dirty;					//相机参数是否改变
public:
	//构造函数：初始观察方向沿-z轴
	Camera();
	Camera(glm::vec3 pos, glm::vec3 target);

	//获取俯仰角
	float getPitch() {
		return pitch;
	}
	//获取偏航角
	float getYaw() {
		return yaw;
	}
	//设置俯仰角
	void setPitch(const float& p) {
		pitch=p;
		dirty = true;
	}
	//设置偏航角
	void setYaw(const float& y) {
		yaw=y;
		dirty = true;
	}

	//计算观察矩阵
	glm::mat4 getViewMatrix();
	//计算投影矩阵
	glm::mat4 getPerspectiveMatrix();

	//设置相机位置
	void setPosition(const glm::vec3& position);
	//获取相机位置
	const glm::vec3& getPosition() { return cameraPos; };
	
	//获取相机前方向
	const glm::vec3& getFront() { return cameraFront; };
	//获取相机右方向
	const glm::vec3& getRight() { return cameraRight; };
	const glm::vec3& getUp() { return cameraUp; };

	/*更新相机参数*/
	void updateCamera();
	// 复位相机参数
	void init();
};

//class CameraController {
//public:
//	CameraController(Camera& cam) : camera(cam) {}
//
//	void update(const InputManager& input, float deltaTime) {
//		const float speed = 5.0f; // m/s
//		glm::vec3 right = glm::normalize(glm::cross(camera.front, camera.up));
//
//		if (input.isKeyPressed(SDL_SCANCODE_W))
//			camera.position += camera.front * speed * deltaTime;
//		if (input.isKeyPressed(SDL_SCANCODE_S))
//			camera.position -= camera.front * speed * deltaTime;
//		if (input.isKeyPressed(SDL_SCANCODE_A))
//			camera.position -= right * speed * deltaTime;
//		if (input.isKeyPressed(SDL_SCANCODE_D))
//			camera.position += right * speed * deltaTime;
//
//		// 鼠标移动控制视角
//		if (input.isMouseButtonDown(SDL_BUTTON_RIGHT)) {
//			glm::vec2 mouseDelta = input.getMouseDelta();
//			float sensitivity = 0.1f;
//
//			yaw += mouseDelta.x * sensitivity;
//			pitch -= mouseDelta.y * sensitivity;
//
//			pitch = std::clamp(pitch, -89.0f, 89.0f);
//
//			glm::vec3 dir;
//			dir.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
//			dir.y = sin(glm::radians(pitch));
//			dir.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
//			camera.front = glm::normalize(dir);
//		}
//	}
//
//private:
//	Camera& camera;
//	float yaw = -90.0f;   // 初始方向：-Z
//	float pitch = 0.0f;
//};
