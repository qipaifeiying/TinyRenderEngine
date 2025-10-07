#pragma once
/* 决定用于渲染的渲染器，相机和场景
*/
#include "Renderer/Renderer.h"
#include "PipelineState/PipelineState.h"
#include "SceneManager/SceneManager.h"
#include "ShaderProgramManager/ShaderProgramManager.h"
#include "ResourceManager/ResourceManager.h"
#include "Utils/Debug.h"


//决定在引擎中负责渲染，渲染方式，相机，场景
class RenderManager {
public:
	//RenderManager(ResourceManager* resourceManager);
	RenderManager(ResourceManager* resourceManager, Camera* camera);

	bool startUp();
	void bind();
	void clear();

	void setPipelineState(PipelineState* pipelineState);
	void renderScene(Scene& scene);

private:
	std::shared_ptr<PipelineState> pipelineState;
	//std::shared_ptr<ShaderProgramManager> shaderProgramManager;
	ResourceManager* resourceManager;
	std::shared_ptr<Renderer> renderer;
	//Camera* camera;
	int currentSceneIndex = -1;
};
