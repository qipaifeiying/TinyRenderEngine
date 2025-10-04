#pragma once
#include <vector>
#include <unordered_map>
#include "ShaderManager/ShaderManager.h"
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
	void useShaderProgram();
	
	void setCamera(Camera* camera);
	void setPrimitive(Primitive primitive);


	void setInt(const std::string& name, int value) const;
	void setFloat(const std::string& name, float value) const;
	void setVec3(const std::string& name, const glm::vec3& value) const;
	void setMat4(std::string, glm::mat4 mat4);



	Primitive primitive;

//private:
	ShaderProgram* sp,*skyBoxsp;
	uint32_t shaderProgramId;
	uint32_t FBO;
	Camera* camera;
};
