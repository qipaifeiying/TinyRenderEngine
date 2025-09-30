#include "RenderManager.h"


RenderManager::RenderManager(ResourceManager* resourceManager,Camera*camera):resourceManager(resourceManager),camera(camera) {
	renderContext = std::make_shared<RenderContext>();

}

RenderManager::RenderManager(ResourceManager* resourceManager,RenderContext* renderContext, Camera* camera) :resourceManager(resourceManager), camera(camera) {
	this->renderContext = std::shared_ptr<RenderContext>(renderContext);
}

void RenderManager::startUp() {

}

void RenderManager::setRenderContext(RenderContext* rc) {
	renderContext = std::shared_ptr<RenderContext>(rc);
}

void RenderManager::renderScene(Scene& scene) {
	//glm::mat4 view = camera->getViewMatrix();
	glEnable(GL_DEPTH_TEST);
	renderContext->useShaderProgram();
	renderContext->setMat4("view", camera->getViewMatrix());
	renderContext->setMat4("projection", camera->getPerspectiveMatrix());
	for (const std::shared_ptr<ModelObject>& modelObj : scene.getModels()) {
		renderModel(*modelObj);
	}
}

void RenderManager::renderModel(ModelObject& modelObj) {
	renderContext->setMat4("model", modelObj.getModelMatrix());
	const MeshGL& meshGL = resourceManager->getMeshGL(modelObj.getId());
	
	renderMesh(meshGL);
}

void RenderManager::renderMesh(const MeshGL& meshGL) {
	glBindVertexArray(meshGL.vao);
	if (renderContext->primitive == Primitive::POINT) {
		glDrawArrays(GL_POINTS, 0, meshGL.vertexCount);
	}
	else if (renderContext->primitive == Primitive::LINE) {
		glDrawElements(GL_LINES, meshGL.indexCount, GL_UNSIGNED_INT, nullptr);
	}
	else {
		glDrawElements(GL_TRIANGLES, meshGL.indexCount, GL_UNSIGNED_INT, nullptr);
	}
}
