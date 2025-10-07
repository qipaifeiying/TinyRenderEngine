#pragma once
#include <cstdint>
#include <glad/glad.h>
#include "Logger/Logger.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Utils/Debug.h"
#include "ShaderProgramManager/ShaderProgramManager.h"

class ResourceManager;
//class ShaderProgramManager;
//#include <>
struct IBLData {
	uint32_t cubemapId;		//立方体贴图
	uint32_t irradianceId;	//对应的辐照度贴图
	uint32_t prefilterEnvMapId;	//预滤波环境贴图
	uint32_t BRDFIntegrationMapId;	//BRDF积分贴图
	IBLData() {
		cubemapId = UINT32_MAX;
		irradianceId = UINT32_MAX;
		prefilterEnvMapId = UINT32_MAX;
		BRDFIntegrationMapId = UINT32_MAX;
	}
};

class IBLGenerator {
	uint32_t cubemapId;
	glm::mat4 captureProjection;
	std::vector<glm::mat4> captureViews;
	ShaderProgram* irradianceConvolutionShader,* prefilterShader,* brdfShader;
	unsigned int captureFBO, captureRBO;

	uint32_t cubemapToIrradiance(ResourceManager* resourceManager);
	uint32_t createPrefilterEnvMap(ResourceManager* resourceManager);
	uint32_t createBRDFIntegrationMap(ResourceManager* resourceManager);
public:
	IBLGenerator();
	~IBLGenerator();
	
	void setCubemapId(uint32_t cubemapIdt);
	void Init(ShaderProgramManager* spmgr);
	void generateIBL(ResourceManager* resourceManager);

};
