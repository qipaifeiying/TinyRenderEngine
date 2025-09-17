#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/vector_angle.hpp>
//#include "CameraExport.h"

class Camera {
public:
	glm::vec3 cameraPos;		//相机位置
	glm::vec3 cameraFront;		//相机面向的方向 单位向量
	glm::vec3 cameraTarget;		//相机注视点 
	glm::vec3 cameraUp;			//相机上向量  单位向量
	glm::vec3 lastCamUp;		//上一个相机上向量 单位向量
	glm::vec3 cameraRight;		//相机右向量 单位向量
	glm::vec3 cameraDir;		//相机正向向量 单位向量
	glm::vec3 worldUp;			//世界坐标上向量 单位向量
	float fov;					//相机视野
	float rotSensitivy;			//旋转灵敏度
	float zoomSensitivy;		//缩放灵敏度
	float moveSensitivity;		//图像平移灵敏度
	float pitch;				//俯仰角
	float yaw;					//偏航角

	Camera();
	/*
	处理光标移动
	xoffset光标x轴偏移量
	yoffset光标y轴偏移量
	*/
	void process_cursor_move(float xoffset, float yoffset);
	/*处理鼠标滚轮
	* 通过前后平移相机实现缩放
	* yoffset 滚轮移动量
	* scroll_sensitivy 滚轮灵敏度
	*/
	void process_scroll(float yoffset);


	/*根据鼠标平移相机
	xoffset 光标x轴偏移量
	yoffset 光标y轴偏移量*/
	//void move(float xoffset, float yoffset);

	/*获取观察矩阵*/
	glm::mat4 get_view_matrix();

	//初始化相机参数
	void init();

	/*更新相机参数*/
	void updateCamera();
};