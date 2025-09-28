#pragma once
#include <vector>
#include <unordered_map>
#include "ShaderManager/ShaderManager.h"
#include "Camera/Camera.h"

//渲染上下文，保存当前渲染使用的shader和framebuffer等
class RenderContext {
public:
	RenderContext();
	RenderContext(ShaderProgram* sp, Camera* camera);
	void setShaderProgram(ShaderProgram* sp);
	void useShaderProgram();
	
	void setCamera(Camera* camera);

	void bindMesh();
	void drawMesh();
	void setUniform();

	void setMat4(std::string, glm::mat4 mat4);
	void bindMaterial();

private:
	ShaderProgram* sp;
	uint32_t shaderProgramId;
	uint32_t FBO;	//framebuffer
	Camera* camera;
};
