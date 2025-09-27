#pragma once
#include <vector>
#include <unordered_map>
#include "ShaderManager/ShaderManager.h"
#include "Camera/Camera.h"

//渲染上下文，保存当前渲染使用的shader和framebuffer等
class RenderContext {
private:
	ShaderManager* shaderManager;
	uint32_t shaderProgramId;
	uint32_t FBO;	//framebuffer
	Camera* camera;
public:
	RenderContext(ShaderManager* shaderManager, Camera* camera);
	void useShaderProgram(const std::string& name);
	void useShaderProgram();
	bool switchShaderProgram(const std::string& name);
	void bindMesh();
	void drawMesh();
	void setUniform();
	void setMat4(std::string, glm::mat4 mat4);
	void bindMaterial();
};
