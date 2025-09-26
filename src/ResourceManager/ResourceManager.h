#pragma once

#include "GPUResourceManager.h"
#include "CPUResourceManager.h"

class ResourceManager {
	std::shared_ptr<CPUResourceManager> cpuResourceManager;
	std::shared_ptr<GPUResourceManager> gpuResourceManager;
public:
	ResourceManager();
	ResourceManager(std::shared_ptr<CPUResourceManager> crm, std::shared_ptr<GPUResourceManager> grm) :
		cpuResourceManager(crm), gpuResourceManager(grm) {}
	const MeshGL& getMeshGL(uint32_t id) { return gpuResourceManager->getMeshGL(id); }
	const int& getVertexCount(uint32_t id) { return cpuResourceManager->getMesh(id)->getVertexCount(); }
	const int& getIndexCount(uint32_t id) { return cpuResourceManager->getMesh(id)->getIndexCount(); }
	const std::shared_ptr<CPUResourceManager>& getCpuResourceManager();
	const std::shared_ptr<GPUResourceManager>& getGpuResourceManager();
};