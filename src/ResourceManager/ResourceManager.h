#pragma once

#include "GPUResourceManager.h"
#include "ModelManager.h"
#include "TextureManager.h"
#include "Cubemap.h"
#include "Logger/Logger.h"
#include "ShaderProgramManager/ShaderProgramManager.h"
#include "IBL.h"
#include "Primetive.h"

class ResourceManager {
	std::shared_ptr<GPUResourceManager> gpuResourceManager;
	std::shared_ptr<ModelManager> modelManager;
	std::shared_ptr<TextureManager> textureManager;
	std::shared_ptr<MeshManager> meshManager;
	std::shared_ptr<ShaderProgramManager> shaderProgramManager;
	std::shared_ptr<Cubemap> cubemap;
	std::shared_ptr<IBLData> iblData;
public:
	ResourceManager();

	//GPU Resource Manager
	MeshGL* getMeshGL(uint32_t id) { return gpuResourceManager->getMeshGL(id); }
	MeshGL* getMeshGLByName(std::string name);
	uint32_t uploadMesh(Mesh* mesh, GLenum usage = GL_STATIC_DRAW, bool isfull = true);
	TextureGL* getTextureGL(uint32_t id) { return gpuResourceManager->getTextureGL(id); }

	//CPU Resource Manager
	const std::shared_ptr<GPUResourceManager>& getGpuResourceManager();

	//ShaderProgram Manager
	ShaderProgramManager* getShaderProgramManager();
	uint32_t loadShaderFromFile(ShaderType type, std::string path);
	ShaderProgram* getShaderProgram(uint32_t id);
	ShaderProgram* getShaderProgram(std::string name);
	uint32_t createShaderProgram(std::string name = "");
	Shader& getShader(uint32_t id);

	//Model Manager
	Model* getModel(uint32_t id);
	uint32_t loadModel(std::string& path);
	void uploadModel(uint32_t id);
	uint32_t addModel(std::shared_ptr<Model> model);

	//Mesh Manager
	Mesh* getMesh(uint32_t id);
	Mesh* getMeshByName(std::string name);
	uint32_t registerMesh(std::shared_ptr<Mesh>);

	//texture Manager
	Texture* getTexture(uint32_t id);
	uint32_t loadTexture(const std::string& path, TextureType type, std::string name, bool isFlip = false);
	uint32_t loadHDRTexture(const std::string& path, TextureType type, std::string name, bool isFlip=true);

	//直接返回Cubemap 类型texture的id
	uint32_t loadCubemap(std::string& dir);
	uint32_t uploadCubemap();

	IBLData* getIBL();
	void setIBLData(IBLData* iblData);
};
