#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"
#include "SceneManager/SceneManager.h"

class Buffer {
public:
	unsigned int id;
	//int size; // in bytes
	GLenum bufferType; // GL_ARRAY_BUFFER, GL_ELEMENT_ARRAY_BUFFER, etc.
	Buffer() : id(0), bufferType(0) {}
	void create(GLenum bufferType, const void* data, int size, GLenum usage);
	void create(GLenum bufferType, const Mesh& mesh, int size, GLenum usage);
	void bind(GLenum bufferType);
	void unbind(GLenum bufferType);
	void destroy();
};

class MeshGPU {
public:
	Buffer vertexBuffer;
	Buffer indexBuffer;
	int indexCount;
};

class RenderManager {
public:
	void renderScene(std::shared_ptr<SceneManager> scene);
private:
	void buildDrawCalls(std::shared_ptr<SceneObject> obj);
};

//class RenderManager {
//public:
//	RenderManager();
//	~RenderManager() {}
//	bool loadShader(const char* vertexPath, const char* fragmentPath);
//	void test();
//	void render();
//private:
//	glm::mat4 m, v, p;			//模型矩阵，视图矩阵，投影矩阵
//	float pSize;				//绘制点大小，默认为2
//	GLfloat* vertices;			//要绘制的数据
//	GLuint VAO, VBO;			//顶点缓冲对象VBO和顶点数组对象VAO
//	Shader shader;				//着色器
//	GLuint modelLoc, viewLoc, projectionLoc;	//着色器变量地址
//	long long pointNum;			//点的数量
//	int propertyNum;			//点的属性长度
//};