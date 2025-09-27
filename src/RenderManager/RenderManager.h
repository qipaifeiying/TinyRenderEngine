#pragma once
/* 决定用于渲染的渲染器，相机和场景
*/
#include "Renderer/Renderer.h"
#include "RenderContext/RenderContext.h"
#include "SceneManager/SceneManager.h"
#include "ShaderManager/ShaderManager.h"

//决定在引擎中负责渲染，渲染方式，相机，场景
class RenderManager {
public:
	RenderManager(std::shared_ptr<ShaderManager> shaderManager,Camera* camera);
	void startUp();
	//场景，相机，渲染器，上下文
	void render(Scene& scene);
	void render(Scene& scene, Renderer& renderer);
private:
	std::shared_ptr<RenderContext> renderContext;
	std::shared_ptr<ShaderManager> shaderManager;
	Camera* camera;
	int currentSceneIndex = -1;
};
