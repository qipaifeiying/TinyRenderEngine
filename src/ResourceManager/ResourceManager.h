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

	const std::shared_ptr<CPUResourceManager>& getCpuResourceManager();
	const int& getVertexCount(uint32_t id) { return cpuResourceManager->getMesh(id)->getVertexCount(); }
	const int& getIndexCount(uint32_t id) { return cpuResourceManager->getMesh(id)->getIndexCount(); }

	const std::shared_ptr<GPUResourceManager>& getGpuResourceManager();
	uint32_t uploadMesh(uint32_t meshId, GLenum usage, bool isfull);
	const MeshGL& getMeshGL(uint32_t id) { return gpuResourceManager->getMeshGL(id); }

	const ShaderManager& getShaderManager();
	const Shader& getShader(uint32_t id);
	uint32_t loadShaderFromFile(ShaderType type, std::string path);
	ShaderProgram* createShaderProgram(std::string name = "");

};