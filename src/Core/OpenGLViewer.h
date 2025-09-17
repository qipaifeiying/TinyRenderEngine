#pragma once
#include <glad/glad.h>;// 管理OpenGL函数指针
#include <GLFW/glfw3.h>
#include "shader.h"
#include "Camera.h"
#include "PointCloud.h"

class OpenGLViewer {
public:
	const GLuint WIDTH = 800, HEIGHT = 600;	//窗口大小
	int height, width;		//窗口大小
	float pSize;			//绘制点大小，默认为2
	GLfloat lastx, lasty;	//记录上一帧鼠标位置
	glm::vec3 offset;		//点云的平移向量
	Camera camera;			//相机
	glm::mat4 model;		//模型矩阵
	GLfloat *vertices;		//要绘制的数据
	GLFWwindow* window;		//窗口
	GLuint VAO, VBO;		//顶点缓冲对象VBO和顶点数组对象VAO
	Shader shader;			//着色器
	GLuint modelLoc, viewLoc, projectionLoc;	//着色器变量地址
	long long pointNum;			//点的数量
	int propertyNum;			//点的属性长度
public:
	OpenGLViewer();

	//初始化数据
	void initData();
	void initData(PointCloud);

	//初始化一个OpenGL窗口
	void initializeOpenGL();
	//绑定顶点数组
	void BindVertexArray();
	//添加着色器
	void addShader();

	//绘制
	void paint();
};

extern OpenGLViewer glviewer;

//函数原型
/*
* 按键回调函数，按下ESC退出窗口
* GLFWwindow指针作为它的第一个参数
* key用来表示按下的按键
* action参数表示这个按键是被按下还是释放
* mode表示是否有Ctrl、Shift、Alt、Super等按钮的操作
* 一个窗口只能注册一个按键回调函数
*/
void key_callback(GLFWwindow* window, int key, int scannode, int action, int mode);
//鼠标回调函数
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
//鼠标按键回调函数
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
//鼠标滚轮按键回调函数
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);