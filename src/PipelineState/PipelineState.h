#pragma once
#include <vector>
#include <unordered_map>
#include "ShaderProgramManager/ShaderProgramManager.h"
#include "Camera/Camera.h"

// 绘制图元
enum struct Primitive: int {
	POINT,LINE,TRIANGLE
};
//管线状态，保存当前渲染使用的shader和framebuffer等
class PipelineState {
public:
	PipelineState();
	PipelineState(Camera* camera, Primitive mode=Primitive::TRIANGLE);
	void setShaderProgram(ShaderProgram* sp);
	
	void setCamera(Camera* camera);
	void setPrimitive(Primitive primitive);

	Primitive primitive;

//private:
	ShaderProgram* sp,*skyBoxsp;
	uint32_t shaderProgramId;
	uint32_t FBO;
	Camera* camera;
};
