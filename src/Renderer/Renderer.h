#pragma once
/* 渲染器管理多个渲染器
 * 渲染器实现不同的渲染方式和管线
*/
#include <vector>
#include "Camera/Camera.h"
#include "SceneManager/SceneManager.h"
#include "RenderContext/RenderContext.h"

class RenderPass {

};

class RenderPipeline {
	std::vector<RenderPass> passes;
};

class Renderer {
public:
	//前向渲染
	void forwardRender(Scene& scene, Camera& camera, RenderContext& rc);
};
