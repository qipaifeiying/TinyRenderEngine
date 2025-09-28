#include "ResourceManager.h"

ResourceManager::ResourceManager() {
	cpuResourceManager = std::make_shared<CPUResourceManager>();
	gpuResourceManager = std::make_shared<GPUResourceManager>();
	shaderManager = std::make_shared<ShaderManager>();
}
//ResourceManager::ResourceManager(std::shared_ptr<CPUResourceManager> crm,std::shared_ptr<GPUResourceManager> grm):
//	cpuResourceManager(crm),gpuResourceManager(grm) {}

const std::shared_ptr<CPUResourceManager>& ResourceManager::getCpuResourceManager() {
	return cpuResourceManager;
}

const std::shared_ptr<GPUResourceManager>& ResourceManager::getGpuResourceManager() {
	return gpuResourceManager;
}
const ShaderManager& ResourceManager::getShaderManager() {
	return *shaderManager;
}
const Shader& ResourceManager::getShader(uint32_t id) {
	return shaderManager->getShader(id);
}
uint32_t ResourceManager::loadShaderFromFile(ShaderType type, std::string path) {
	return shaderManager->loadShaderFromFile(type, path);

}

ShaderProgram* ResourceManager::createShaderProgram(std::string name = "") {
	return shaderManager->createShaderProgram(name).get();
}
