#include "Renderer.h"
ForwardRenderer::ForwardRenderer(PipelineState* pipelineState, ResourceManager* resourceManager) :
	Renderer(pipelineState, resourceManager) {

}

void ForwardRenderer::render(Scene& scene) {

	pipelineState->sp->use();
	pipelineState->sp->setMat4("view", pipelineState->camera->getViewMatrix());
	pipelineState->sp->setMat4("projection", pipelineState->camera->getPerspectiveMatrix());
	pipelineState->sp->setVec3("viewPos", pipelineState->camera->getPosition());
	for (const std::shared_ptr<ModelObject>& modelObj : scene.getModels()) {
		renderModel(*modelObj);

		IBLData* iblData = resourceManager->getIBL();
		//暂时手动指定纹理单元，添加天空盒纹理
		glActiveTexture(GL_TEXTURE0 + 7);
		glBindTexture(GL_TEXTURE_CUBE_MAP, iblData->irradianceId);
		pipelineState->sp->setInt("irradianceMap", 7);
		glActiveTexture(GL_TEXTURE0 + 8);
		glBindTexture(GL_TEXTURE_CUBE_MAP, iblData->prefilterEnvMapId);
		pipelineState->sp->setInt("prefilterMap", 8);
		glActiveTexture(GL_TEXTURE0 + 9);
		glBindTexture(GL_TEXTURE_2D, iblData->BRDFIntegrationMapId);
		pipelineState->sp->setInt("brdfLUT", 9);
	}
	bindLight(scene.getLights());

	renderSkyBox(*scene.getSkyBox());

}
void ForwardRenderer::renderSkyBox(SkyBox& skyBox) {

	// draw skybox as last
	glDepthFunc(GL_LEQUAL);		// 深度值相同时可以通过测试
	//glDepthMask(GL_FALSE);		// 禁用深度写入
	pipelineState->skyBoxsp->use();
	glm::mat4 view = glm::mat4(glm::mat3(pipelineState->camera->getViewMatrix())); // remove translation from the view matrix
	pipelineState->skyBoxsp->setMat4("view", view);
	pipelineState->skyBoxsp->setMat4("projection", pipelineState->camera->getPerspectiveMatrix());
	// skybox cube
	MeshGL* meshGL = resourceManager->getMeshGLByName("Cube");
	glBindVertexArray(meshGL->vao);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, skyBox.cubemapId);
	glDrawElements(GL_TRIANGLES, meshGL->indexCount, GL_UNSIGNED_INT,nullptr);
	glBindVertexArray(0);

	//glDepthMask(GL_TRUE);
	glDepthFunc(GL_LESS); // 恢复默认设置
}

void ForwardRenderer::renderModel(ModelObject& modelObj) {
	glm::mat4 model = glm::mat4(1.0f);  // 单位矩阵
	model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	pipelineState->sp->setMat4("model", model);
	//pipelineState->sp->setMat4("model", modelObj.getModelMatrix());
	//renderContext->setFloat("shininess", 32);		//反光度统一设置为32
	for (auto meshid : resourceManager->getModel(modelObj.getId())->getMeshes()) {
		Mesh* mesh = resourceManager->getMesh(meshid);
		MeshGL* meshGL = resourceManager->getMeshGL(meshid);
		BindMaterial(mesh->textures);

		renderMesh(*meshGL);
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
				pipelineState->sp->setVec3(pointLight->name + number + ".position", pointLight->position);
				pipelineState->sp->setVec3(pointLight->name + number + ".color", pointLight->color);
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
		TextureGL* textureGL = resourceManager->getTextureGL(textures[i]);
		Texture* texture = resourceManager->getTexture(textures[i]);
		glActiveTexture(GL_TEXTURE0 + i); // 激活指定的纹理单元
		std::string number;
		TextureType type = texture->type;
		number = std::to_string(num[static_cast<int>(type)]++);

		glBindTexture(GL_TEXTURE_2D, textureGL->textureGLId);
		pipelineState->sp->setInt(texture->name + number, i);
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
