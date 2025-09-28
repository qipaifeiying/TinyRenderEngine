#pragma once

#include "GPUResourceManager.h"
#include "CPUResourceManager.h"
#include "ShaderManager/ShaderManager.h"

class ResourceManager {
	std::shared_ptr<CPUResourceManager> cpuResourceManager;
	std::shared_ptr<GPUResourceManager> gpuResourceManager;
	std::shared_ptr<ShaderManager> shaderManager;
public:
	ResourceManager();
	ResourceManager(std::shared_ptr<CPUResourceManager> crm, std::shared_ptr<GPUResourceManager> grm) :
		cpuResourceManager(crm), gpuResourceManager(grm) {}

	//GPU Resource Manager
	const std::shared_ptr<CPUResourceManager>& getCpuResourceManager();

	const MeshGL& getMeshGL(uint32_t id) { return gpuResourceManager->getMeshGL(id); }
	uint32_t uploadMesh(uint32_t meshId, GLenum usage = GL_STATIC_DRAW, bool isfull = true);


	//CPU Resource Manager
	const std::shared_ptr<GPUResourceManager>& getGpuResourceManager();
	const int& getVertexCount(uint32_t id) { return cpuResourceManager->getMesh(id)->getVertexCount(); }
	const int& getIndexCount(uint32_t id) { return cpuResourceManager->getMesh(id)->getIndexCount(); }
	uint32_t loadMesh(std::string& path);

	//Shader Manager
	const ShaderManager& getShaderManager();
	const Shader& getShader(uint32_t id);
	uint32_t loadShaderFromFile(ShaderType type, std::string path);

	//ShaderProgram Manager
	ShaderProgram* getShaderProgram(uint32_t id);
	uint32_t createShaderProgram(std::string name = "");

};