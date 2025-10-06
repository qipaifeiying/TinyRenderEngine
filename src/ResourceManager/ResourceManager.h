#pragma once

#include "GPUResourceManager.h"
#include "ModelManager.h"
#include "TextureManager.h"
#include "Cubemap.h"
#include "Logger/Logger.h"


class ResourceManager {
	std::shared_ptr<GPUResourceManager> gpuResourceManager;
	std::shared_ptr<ModelManager> modelManager;
	std::shared_ptr<TextureManager> textureManager;
	std::shared_ptr<MeshManager> meshManager;
	std::shared_ptr<Cubemap> cubemap;
public:
	ResourceManager();

	//GPU Resource Manager
	const std::shared_ptr<ModelManager>& getModelManager();

	const MeshGL& getMeshGL(uint32_t id) { return gpuResourceManager->getMeshGL(id); }
	uint32_t uploadMesh(Mesh* mesh, GLenum usage = GL_STATIC_DRAW, bool isfull = true);
	TextureGL* getTextureGL(uint32_t id) { return gpuResourceManager->getTextureGL(id); }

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
	uint32_t loadTexture(const std::string& path, TextureType type, std::string name, bool isFlip = false);
	uint32_t loadHDRTexture(const std::string& path, TextureType type, std::string name, bool isFlip=true);
	uint32_t readHDR(std::string& path);

	//Cubemap
	std::vector<uint32_t> loadCubemap(std::string& dir);
	uint32_t uploadCubemap();

	//天空盒立方体
	uint32_t uploadSkyBoxCubeMesh();
	uint32_t cubemapToIrradiance(uint32_t cubemapIdt=UINT32_MAX);
	//计算预滤波环境贴图
	uint32_t createPrefilterEnvMap();

	//计算BRDF积分贴图
	uint32_t createBRDFIntegrationMap();
	//uint32_t loadSkyBox(std::string& dir);
	//uint32_t getSkyBox() { return skyBox->textureId; }
};
