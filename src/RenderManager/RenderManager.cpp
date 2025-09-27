#include "RenderManager.h"


RenderManager::RenderManager(std::shared_ptr<ShaderManager> shaderManager,Camera*camera):shaderManager(shaderManager) {
	renderContext = std::make_shared<RenderContext>(shaderManager);
}
void RenderManager::startUp() {

}

void RenderManager::render(Scene& scene) {
	scene.draw(*renderContext, *camera);
}

void RenderManager::render(Scene& scene, Renderer& renderer){

}
