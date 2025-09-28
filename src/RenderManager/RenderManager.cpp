#include "RenderManager.h"


RenderManager::RenderManager(ResourceManager* resourceManager,Camera*camera):resourceManager(resourceManager),camera(camera) {
	renderContext = std::make_shared<RenderContext>();

}

void RenderManager::startUp() {
	uint32_t s1 = resourceManager->loadShaderFromFile(ShaderType::VertexShader, std::string(PROJECT_ROOT_DIR) + "/shaders/basic.vs");
	uint32_t s2 = resourceManager->loadShaderFromFile(ShaderType::VertexShader, std::string(PROJECT_ROOT_DIR) + "/shaders/basic.fs");
	ShaderProgram* sp = resourceManager->createShaderProgram();

	sp->attachShader(resourceManager->getShader(s1));
	sp->attachShader(resourceManager->getShader(s2));
	sp->link();
	renderContext->setShaderProgram(sp);
	renderContext->setCamera(camera);
}

void RenderManager::renderScene(Scene& scene) {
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
	
	glDrawArrays(GL_POINTS, 0, resourceManager->getVertexCount(meshGL.id));

	//glDrawElements(GL_LINES,0,GL_UNSIGNED_INT, nullptr);

	//glDrawElements(GL_TRIANGLES,0, GL_UNSIGNED_INT,nullptr)

}
