#pragma once

#include "GPUResourceManager.h"
#include "ModelManager.h"
#include "ShaderManager/ShaderManager.h"
#include "TextureManager.h"

#include "Logger/Logger.h"

class ResourceManager {
	std::shared_ptr<GPUResourceManager> gpuResourceManager;
	std::shared_ptr<ShaderManager> shaderManager;
	std::shared_ptr<ModelManager> modelManager;
	std::shared_ptr<TextureManager> textureManager;
	std::shared_ptr<MeshManager> meshManager;
public:
	ResourceManager();

	//GPU Resource Manager
	const std::shared_ptr<ModelManager>& getModelManager();

	const MeshGL& getMeshGL(uint32_t id) { return gpuResourceManager->getMeshGL(id); }
	uint32_t uploadMesh(Mesh* mesh, GLenum usage = GL_STATIC_DRAW, bool isfull = true);
	const TextureGL& getTextureGL(uint32_t id) { return gpuResourceManager->getTextureGL(id); }

	//CPU Resource Manager
	const std::shared_ptr<GPUResourceManager>& getGpuResourceManager();

	//Shader Manager
	const ShaderManager& getShaderManager();
	const Shader& getShader(uint32_t id);
	uint32_t loadShaderFromFile(ShaderType type, std::string path);

	//ShaderProgram Manager
	ShaderProgram* getShaderProgram(uint32_t id);
	uint32_t createShaderProgram(std::string name = "");

	//Model Manager
	Model* getModel(uint32_t id);
	uint32_t loadModel(std::string& path);
	void uploadModel(uint32_t id);
	uint32_t addModel(std::shared_ptr<Model> model);

	//Mesh Manager
	Mesh* getMesh(uint32_t id);

	//texture Manager
	Texture* getTexture(uint32_t id);
};
