#include "ResourceManager.h"

ResourceManager::ResourceManager() {
	gpuResourceManager = std::make_shared<GPUResourceManager>();
	shaderManager = std::make_shared<ShaderManager>();
	textureManager = std::make_shared<TextureManager>();
	meshManager = std::make_shared<MeshManager>();
	modelManager = std::make_shared<ModelManager>(textureManager.get(), meshManager.get());
}
//ResourceManager::ResourceManager(std::shared_ptr<CPUResourceManager> crm,std::shared_ptr<GPUResourceManager> grm):
//	cpuResourceManager(crm),gpuResourceManager(grm) {}

const std::shared_ptr<GPUResourceManager>& ResourceManager::getGpuResourceManager() {
	return gpuResourceManager;
}

uint32_t ResourceManager::uploadMesh(Mesh* mesh, GLenum usage, bool isfull) {

	gpuResourceManager->uploadMesh(mesh);
	for (uint32_t textureId : mesh->textures) {
		
		gpuResourceManager->uploadTexture(textureManager->getTextureById(textureId));
	}
	return mesh->id;
}
uint32_t ResourceManager::loadModel(std::string& path) {
	return modelManager->loadModel(path);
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

	for (auto meshid : model->getMeshes()) {
		Mesh* mesh = getMesh(meshid);
		uploadMesh(mesh);
	}
}

uint32_t ResourceManager::addModel(std::shared_ptr<Model> model) {
	return modelManager->registerModel(model);
}

Mesh* ResourceManager::getMesh(uint32_t id) {
	return meshManager ->getMeshById(id);
}
Texture* ResourceManager::getTexture(uint32_t id) {
	return textureManager->getTextureById(id);
}