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
	renderContext->setVec3("viewPos", camera->getPosition());
	for (const std::shared_ptr<ModelObject>& modelObj : scene.getModels()) {
		renderModel(*modelObj);
	}
	bindLight(scene.getLights());
}

void RenderManager::renderModel(ModelObject& modelObj) {
	renderContext->setMat4("model", modelObj.getModelMatrix());
	//renderContext->setFloat("shininess", 32);		//反光度统一设置为32
	for (auto meshid : resourceManager->getModel(modelObj.getId())->getMeshes()){
		Mesh* mesh = resourceManager->getMesh(meshid);
		const MeshGL& meshGL = resourceManager->getMeshGL(meshid);
		BindMaterial(mesh->textures);

		renderMesh(meshGL);
	}
}
void RenderManager::bindLight(std::vector<std::shared_ptr<LightObject>>& lightObjs) {

	std::vector<int> num(3, 1);
	for (int i = 0; i < lightObjs.size();i++) {
		Light* light = lightObjs[i]->getLight();
		
		std::string number = std::to_string(num[static_cast<int>(light->type)]++);

		switch (light->type) {
			{
			case LightType::DIRECTIONAL:
				DirectionalLight* dirLight = dynamic_cast<DirectionalLight*>(light);

				break;
			}
			{
			case LightType::POINT:
				PointLight* pointLight = dynamic_cast<PointLight*>(light);
				renderContext->setVec3(pointLight->name + number + ".position", pointLight->position);
				renderContext->setVec3(pointLight->name + number + ".color", pointLight->color);
				break;
			}
			{
			case LightType::SPOT:
				SpotLight* spotLight = dynamic_cast<SpotLight*>(light);
				break;
			}
		}
	}
}

void RenderManager::BindMaterial(std::vector<uint32_t> textures) {
	// bind appropriate textures

	std::vector<int> num(static_cast<int>(TextureType::COUNT), 1);//存储各种类型的编号
	for (unsigned int i = 0; i < textures.size(); i++)
	{
		TextureGL textureGL = resourceManager->getTextureGL(textures[i]);

		glActiveTexture(GL_TEXTURE0 + i); // 激活指定的纹理单元
		std::string number;
		TextureType type = textureGL.type;
		number = std::to_string(num[static_cast<int>(type)]++);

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
