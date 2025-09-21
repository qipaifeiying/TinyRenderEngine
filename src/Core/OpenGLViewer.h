#pragma once
#include "shader.h"
#include "Camera.h"
#include "stb_image.h"
#include <vector>
#include <GLFW/glfw3.h>

class OpenGLViewer {
public:
	const GLuint WIDTH = 800, HEIGHT = 600;	//窗口大小
	int height, width;		//窗口大小
	float pSize;			//绘制点大小，默认为1

	GLfloat lastx, lasty;	//记录上一帧鼠标位置
	glm::vec3 offset;		//点云的平移向量
	Camera camera;			//相机

	glm::mat4 model;		//模型矩阵

	GLFWwindow* window;			//窗口
	//extern glm::vec3 rotationAxis;  //物体旋转轴
	//extern float angle;             //物体旋转角度
	//GLint* index;				//顶点索引

	//顶点缓冲对象VBO和顶点数组对象VAO
	GLuint cubeVAO, cubeVBO, planeVAO,planeVBO,quadVAO,quadVBO;
	//着色器
	Shader shader, screenShader;

	//纹理
	unsigned int texture1, texture2, colorBuffer, rboDepth;
	//帧缓冲
	unsigned int framebuffer, textureColorBufferMultiSampled, rbo, intermediateFBO, screenTexture;
	//点的数量
	int pointNum;
	std::vector<glm::vec3> lightPositions;
	std::vector<glm::vec3> lightColors;
	bool bloom = true;
	bool bloomKeyPressed = false;
	float exposure = 1.0f;



	void renderQuad();
	void renderCube();

public:
	OpenGLViewer();
	
	//初始化一个OpenGL窗口
	void initializeOpenGL();

	//添加着色器
	void addShader();

	//绘制
	void paint();
	/*
	* 按键回调函数，按下ESC退出窗口
	* GLFWwindow指针作为它的第一个参数
	* key用来表示按下的按键
	* action参数表示这个按键是被按下还是释放
	* mode表示是否有Ctrl、Shift、Alt、Super等按钮的操作
	* 一个窗口只能注册一个按键回调函数
	*/
	void key_callback(GLFWwindow* window, int key, int scannode, int action, int mode);
	static void static_key_callback(GLFWwindow* window, int key, int scannode, int action, int mode);
	//鼠标按键回调函数
	void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
	static void static_mouse_button_callback(GLFWwindow* window, int button, int action, int mods);

	//鼠标回调函数
	void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
	static void static_cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
	//鼠标滚轮按键回调函数
	void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
	static void static_scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

};




// 打印矩阵
void printMatrix4(const glm::mat4 matrix);
// 加载纹理
unsigned int loadTexture(std::string path);