#include "ResourceManager.h"
#include "stb_image.h"

ResourceManager::ResourceManager() {
	
	textureManager = std::make_shared<TextureManager>();
	meshManager = std::make_shared<MeshManager>();
	modelManager = std::make_shared<ModelManager>(textureManager.get(), meshManager.get());
	shaderProgramManager = std::make_shared<ShaderProgramManager>();
	gpuResourceManager = std::make_shared<GPUResourceManager>(shaderProgramManager.get());
}
//ResourceManager::ResourceManager(std::shared_ptr<CPUResourceManager> crm,std::shared_ptr<GPUResourceManager> grm):
//	cpuResourceManager(crm),gpuResourceManager(grm) {}

const std::shared_ptr<GPUResourceManager>& ResourceManager::getGpuResourceManager() {
	return gpuResourceManager;
}
MeshGL* ResourceManager::getMeshGLByName(std::string name) {
	Mesh* mesh = getMeshByName(name);
	if(!mesh) {
		if (name == "Cube") {
			mesh = new Cube();
		}
		else if (name == "Quad") {
			mesh = new Quad();
		}
		else {
			return nullptr;
		}
		registerMesh(std::shared_ptr<Mesh>(mesh));
		uploadMesh(mesh);
	}
	return getMeshGL(mesh->id);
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
ShaderProgramManager* ResourceManager::getShaderProgramManager() {
	return shaderProgramManager.get();
}
uint32_t ResourceManager::loadShaderFromFile(ShaderType type, std::string path) {
	return gpuResourceManager->loadShaderFromFile(type, path);
}

uint32_t ResourceManager::createShaderProgram(std::string name) {
	return gpuResourceManager->createShaderProgram(name);
}
Shader& ResourceManager::getShader(uint32_t id) {
	return shaderProgramManager->getShader(id);
}
ShaderProgram* ResourceManager::getShaderProgram(uint32_t id) {
	auto it = gpuResourceManager->getShaderProgram(id);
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
Mesh* ResourceManager::getMeshByName(std::string name) {
	return meshManager->getMeshByName(name);
}
uint32_t ResourceManager::registerMesh(std::shared_ptr<Mesh> mesh) {
	return meshManager->registerMesh(mesh);
}

Texture* ResourceManager::getTexture(uint32_t id) {
	return textureManager->getTextureById(id);
}
uint32_t ResourceManager::loadTexture(const std::string& path, TextureType type, std::string name,bool isFlip) {
	return textureManager->loadTexture(path, type, name,isFlip);
}
uint32_t ResourceManager::loadHDRTexture(const std::string& path, TextureType type, std::string name, bool isFlip) {
	return textureManager->loadHDRTexture(path, type, name, isFlip);
}


uint32_t ResourceManager::loadCubemap(std::string& dir) {
	std::vector<uint32_t> textures;
	cubemap = std::make_shared<Cubemap>();
	// hdr格式全景图，读取成一张2d纹理直接使用，或者转成立方体贴图，这里转成立方体贴图的形式读取，返回六张纹理图
	if (getFileExtension(dir) == ".hdr") {
		textures.push_back(loadHDRTexture(dir, TextureType::CUBEMAP, "CubeMap",true));
		cubemap->textures = textures;
		cubemap->isHDR = true;
		cubemap->path = dir;
	}
	// 六张线性空间图
	else {
		
		std::vector<std::string> texture_faces = cubemap->texture_faces;

		for (int i = 0; i < texture_faces.size(); i++)
		{
			std::string filepath = normalizePath(dir + "\\" + texture_faces[i]);
			textures.push_back(loadTexture(filepath, TextureType::CUBEMAP, "CubeMap"));
		}

		cubemap->textures = textures;
		cubemap->path = dir;
		//cubemapTextures = textureID;
	}
	std::vector<Texture*>textureDatas;
	for (int i = 0; i < textures.size(); i++) {
		textureDatas.push_back(getTexture(textures[i]));
	}
	if (cubemap->isHDR) {
		//等距柱状投影
		return gpuResourceManager->equirectangularMapToCubemap(textureDatas[0]);
	}
	else {
		return gpuResourceManager->uploadCubemap(textureDatas);
	}
}
IBLData* ResourceManager::getIBL() {
	return iblData.get();
}

void ResourceManager::setIBLData(IBLData* iblDatat) {
	iblData = std::shared_ptr<IBLData>(iblDatat);
}
