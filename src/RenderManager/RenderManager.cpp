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
	for (auto mesh : resourceManager->getModel(modelObj.getId())->getMeshes()){
		const MeshGL& meshGL = resourceManager->getMeshGL(mesh->id);
		BindMaterial(mesh->textures);
		renderMesh(meshGL);
	}
}
void RenderManager::BindMaterial(std::vector<uint32_t> textures) {
	// bind appropriate textures
	unsigned int diffuseNr = 1;
	unsigned int specularNr = 1;
	unsigned int normalNr = 1;
	unsigned int heightNr = 1;
	for (unsigned int i = 0; i < textures.size(); i++)
	{
		TextureGL textureGL = resourceManager->getTextureGL(textures[i]);

		glActiveTexture(GL_TEXTURE0 + i); // 激活指定的纹理单元
		std::string number;
		TextureType type = textureGL.type;
		switch (type) {
		case TextureType::DIFFUSE:
			number = std::to_string(diffuseNr++);
			break;
		case TextureType::SPECULAR:
			number = std::to_string(specularNr++);
			break;
		case TextureType::NORMAL:
			number = std::to_string(normalNr++);
			break;
		case TextureType::HEIGHT:
			number = std::to_string(heightNr++);
			break;
		}

		glBindTexture(GL_TEXTURE_2D, textureGL.textureGLId);
		renderContext->setInt(textureGL.name + number, i);
	}
	glActiveTexture(GL_TEXTURE0);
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
	glBindVertexArray(0);
}
