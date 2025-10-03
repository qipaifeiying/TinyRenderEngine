#pragma once
/* 决定用于渲染的渲染器，相机和场景
*/
#include "Renderer/Renderer.h"
#include "PipelineState/PipelineState.h"
#include "SceneManager/SceneManager.h"
#include "ShaderManager/ShaderManager.h"
#include "ResourceManager/ResourceManager.h"
#include "Utils/Debug.h"


//决定在引擎中负责渲染，渲染方式，相机，场景
class RenderManager {
public:
	RenderManager(ResourceManager* resourceManager,Camera* camera);
	RenderManager(ResourceManager* resourceManager, PipelineState* pipelineState, Camera* camera);

	void startUp();
	//场景，相机，渲染器，上下文
	void renderScene(Scene& scene, Renderer& renderer);
	void renderScene(Scene& scene);
	void renderModel(ModelObject& modelObj);
	void renderMesh(const MeshGL& meshGL);
	void bindLight(std::vector<std::shared_ptr<LightObject>>& lights);
	void bindMesh(GLuint id);
	void setPipelineState(PipelineState* pipelineState);
	void BindMaterial(std::vector<uint32_t> textures);

private:
	std::shared_ptr<PipelineState> pipelineState;
	std::shared_ptr<ShaderManager> shaderManager;
	ResourceManager* resourceManager;
	Camera* camera;
	int currentSceneIndex = -1;
};
