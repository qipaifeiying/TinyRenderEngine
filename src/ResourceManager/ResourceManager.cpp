#include "ResourceManager.h"

ResourceManager::ResourceManager() {
	cpuResourceManager = std::make_shared<CPUResourceManager>();
	gpuResourceManager = std::make_shared<GPUResourceManager>();
}
//ResourceManager::ResourceManager(std::shared_ptr<CPUResourceManager> crm,std::shared_ptr<GPUResourceManager> grm):
//	cpuResourceManager(crm),gpuResourceManager(grm) {}

const std::shared_ptr<CPUResourceManager>& ResourceManager::getCpuResourceManager() {
	return cpuResourceManager;
}

const std::shared_ptr<GPUResourceManager>& ResourceManager::getGpuResourceManager() {
	return gpuResourceManager;
}