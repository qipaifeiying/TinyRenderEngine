#include "ResourceManager.h"

ResourceManager::ResourceManager() {
	cpuResourceManager = std::make_shared<CPUResourceManager>();
	gpuResourceManager = std::make_shared<GPUResourceManager>();
	shaderManager = std::make_shared<ShaderManager>();
	modelManager = std::make_shared<ModelManager>();
}
//ResourceManager::ResourceManager(std::shared_ptr<CPUResourceManager> crm,std::shared_ptr<GPUResourceManager> grm):
//	cpuResourceManager(crm),gpuResourceManager(grm) {}

const std::shared_ptr<CPUResourceManager>& ResourceManager::getCpuResourceManager() {
	return cpuResourceManager;
}

const std::shared_ptr<GPUResourceManager>& ResourceManager::getGpuResourceManager() {
	return gpuResourceManager;
}

uint32_t ResourceManager::uploadMesh(uint32_t meshId, GLenum usage, bool isfull) {
	auto mesh = cpuResourceManager->getMesh(meshId);

	gpuResourceManager->uploadMesh(mesh.get());

	return mesh->id;
}
uint32_t ResourceManager::loadMesh(std::string& path) {
	return cpuResourceManager->loadMesh(path);
}

const ShaderManager& ResourceManager::getShaderManager() {
	return *shaderManager;
}

const Shader& ResourceManager::getShader(uint32_t id) {
	return shaderManager->getShader(id);
}

uint32_t ResourceManager::loadShaderFromFile(ShaderType type, std::string path) {
	LOG_INFO("加载Shader: {}", path);
	if (!fs::exists(fs::path(path))) {
		LOG_ERROR("Shader文件:{} 不存在！", path);
		return UINT32_MAX;
	}
	return shaderManager->loadShaderFromFile(type, path);
}

uint32_t ResourceManager::createShaderProgram(std::string name) {
	return shaderManager->createShaderProgram(name);
}

ShaderProgram* ResourceManager::getShaderProgram(uint32_t id) {
	auto it = shaderManager->getShaderProgram(id);
	return it;
}

Model* ResourceManager::getModel(uint32_t id) {
	return modelManager->getModel(id).get();
}

void ResourceManager::uploadModel(uint32_t id) {
	Model* model = modelManager->getModel(id).get();
	for (int meshid : model->getMeshIds()) {
		uploadMesh(meshid);
	}
}

uint32_t ResourceManager::addModel(std::shared_ptr<Model> model) {
	return modelManager->registerModel(model);
	
}
