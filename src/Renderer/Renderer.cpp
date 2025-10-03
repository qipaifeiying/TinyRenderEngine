#include "Renderer.h"
ForwardRenderer::ForwardRenderer(PipelineState* pipelineState, ResourceManager* resourceManager) :
	Renderer(pipelineState, resourceManager) {

}

void ForwardRenderer::render(Scene& scene) {
	pipelineState->useShaderProgram();
	pipelineState->setMat4("view", pipelineState->getCamera().getViewMatrix());
	pipelineState->setMat4("projection", pipelineState->getCamera().getPerspectiveMatrix());
	pipelineState->setVec3("viewPos", pipelineState->getCamera().getPosition());
	for (const std::shared_ptr<ModelObject>& modelObj : scene.getModels()) {
		renderModel(*modelObj);
	}
	bindLight(scene.getLights());
}

void ForwardRenderer::renderModel(ModelObject& modelObj) {
	pipelineState->setMat4("model", modelObj.getModelMatrix());
	//renderContext->setFloat("shininess", 32);		//反光度统一设置为32
	for (auto meshid : resourceManager->getModel(modelObj.getId())->getMeshes()) {
		Mesh* mesh = resourceManager->getMesh(meshid);
		const MeshGL& meshGL = resourceManager->getMeshGL(meshid);
		BindMaterial(mesh->textures);

		renderMesh(meshGL);
	}
}
void ForwardRenderer::bindLight(std::vector<std::shared_ptr<LightObject>>& lightObjs) {

	std::vector<int> num(3, 1);
	for (int i = 0; i < lightObjs.size(); i++) {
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
				pipelineState->setVec3(pointLight->name + number + ".position", pointLight->position);
				pipelineState->setVec3(pointLight->name + number + ".color", pointLight->color);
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

void ForwardRenderer::BindMaterial(std::vector<uint32_t> textures) {
	// bind appropriate textures

	std::vector<int> num(static_cast<int>(TextureType::COUNT), 1);//存储各种类型的编号
	for (unsigned int i = 0; i < textures.size(); i++)
	{
		TextureGL textureGL = resourceManager->getTextureGL(textures[i]);
		Texture* texture = resourceManager->getTexture(textures[i]);
		glActiveTexture(GL_TEXTURE0 + i); // 激活指定的纹理单元
		std::string number;
		TextureType type = texture->type;
		number = std::to_string(num[static_cast<int>(type)]++);

		glBindTexture(GL_TEXTURE_2D, textureGL.textureGLId);
		pipelineState->setInt(texture->name + number, i);
	}
	glActiveTexture(GL_TEXTURE0);
}

void ForwardRenderer::renderMesh(const MeshGL& meshGL) {
	glBindVertexArray(meshGL.vao);

	if (pipelineState->primitive == Primitive::POINT) {
		glDrawArrays(GL_POINTS, 0, meshGL.vertexCount);
	}
	else if (pipelineState->primitive == Primitive::LINE) {
		glDrawElements(GL_LINES, meshGL.indexCount, GL_UNSIGNED_INT, nullptr);
	}
	else {
		glDrawElements(GL_TRIANGLES, meshGL.indexCount, GL_UNSIGNED_INT, nullptr);
	}
	glBindVertexArray(0);
}
