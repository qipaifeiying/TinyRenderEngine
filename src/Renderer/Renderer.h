#pragma once
/* 渲染器管理多个渲染器
 * 渲染器实现不同的渲染方式和管线
*/
#include <vector>
#include "Camera/Camera.h"
#include "SceneManager/SceneManager.h"
#include "PipelineState/PipelineState.h"
#include "ResourceManager/ResourceManager.h"
#include "Logger/Logger.h"
#include "RHI/RHI.h"

class RenderPass {

};

class Renderer {
protected:
	PipelineState* pipelineState;
	ResourceManager* resourceManager;
public:
	Renderer(PipelineState* pipelineStatet, ResourceManager* resourceManager) :pipelineState(pipelineStatet), resourceManager(resourceManager){}

	virtual void render(Scene&)=0;
};

class ForwardRenderer :public Renderer{
public:
	ForwardRenderer(PipelineState* pipelineState, ResourceManager* resourceManager);

	//前向渲染
	void render(Scene& scene);
	void renderModel(ModelObject& modelObj);
	void renderSkyBox(SkyBox& skyBox);
	void bindLight(std::vector<std::shared_ptr<LightObject>>& lightObjs);
	void BindMaterial(std::vector<uint32_t> textures);
	void renderMesh(const MeshGL& meshGL);
};

class RenderPipeline {
	std::vector<RenderPass> passes;
};

class IBLCreator {
public:
	void Init();
	unsigned int EquirectangularToCubemap(unsigned int hdrTexture, ResourceManager* rm = nullptr);
	unsigned int GenerateIrradianceMap(unsigned int envCubemap, ResourceManager* rm = nullptr);
	unsigned int GeneratePrefilterMap(unsigned int envCubemap, ResourceManager* rm = nullptr);
	unsigned int GenerateBRDFLUT(ResourceManager* rm = nullptr);
private:
	unsigned int captureFBO, captureRBO;
	unsigned int cubeVAO;
	Shader* equirectShader;
	Shader* irradianceShader;
	Shader* prefilterShader;
	Shader* brdfShader;
};

class SkyBoxRenderer {
public:
	//SkyBox skyBox;


	void render(SkyBox& skyBox);
};
