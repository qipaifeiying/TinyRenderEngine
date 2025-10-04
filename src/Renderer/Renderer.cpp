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
	}
	bindLight(scene.getLights());
	//暂时手动指定纹理单元
	glActiveTexture(GL_TEXTURE0 + 7);
	glBindTexture(GL_TEXTURE_CUBE_MAP, scene.getSkyBox()->cubemapId);
	pipelineState->sp->setInt("skybox", 7);
	pipelineState->sp->setInt("lightmapMode", 2);
	pipelineState->sp->setFloat("bakedLightScale", 0.5);
	pipelineState->sp->setBool("debugLightmap", false);

	renderSkyBox(*scene.getSkyBox());

}
void ForwardRenderer::renderSkyBox(SkyBox& skyBox) {
	if (pipelineState->skyBoxsp == nullptr) {
		std::string path = std::string(PROJECT_ROOT_DIR) + "/shaders/skyBox.vs";
		uint32_t s1 = resourceManager->loadShaderFromFile(ShaderType::VertexShader, path);
		if (s1 == UINT32_MAX) {
			LOG_ERROR("Shader {} 加载失败", path);
			exit(1);
		}
		path = std::string(PROJECT_ROOT_DIR) + "/shaders/skyBox.fs";
		uint32_t s2 = resourceManager->loadShaderFromFile(ShaderType::FragmentShader, path);
		if (s2 == UINT32_MAX) {
			LOG_ERROR("Shader {} 加载失败", path);
			exit(1);
		}

		LOG_INFO("链接skyBoxShaderProgram");
		uint32_t spid = resourceManager->createShaderProgram("skyBox");
		pipelineState->skyBoxsp = resourceManager->getShaderProgram(spid);

		pipelineState->skyBoxsp->attachShader(resourceManager->getShader(s1));
		pipelineState->skyBoxsp->attachShader(resourceManager->getShader(s2));

		if (!pipelineState->skyBoxsp->link()) {
			LOG_ERROR("ShaderProgram {} 链接失败", pipelineState->skyBoxsp->name);
			exit(1);
		}
		pipelineState->skyBoxsp->use();

		pipelineState->skyBoxsp->setInt("skybox",0);
	}
	// draw skybox as last
	glDepthFunc(GL_LEQUAL);		// 深度值相同时可以通过测试
	//glDepthMask(GL_FALSE);		// 禁用深度写入
	pipelineState->skyBoxsp->use();
	glm::mat4 view = glm::mat4(glm::mat3(pipelineState->camera->getViewMatrix())); // remove translation from the view matrix
	pipelineState->skyBoxsp->setMat4("view", view);
	pipelineState->skyBoxsp->setMat4("projection", pipelineState->camera->getPerspectiveMatrix());
	// skybox cube
	const MeshGL& meshGL = resourceManager->getMeshGL(skyBox.meshGLId);
	glBindVertexArray(meshGL.vao);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, skyBox.cubemapId);
	glDrawElements(GL_TRIANGLES, meshGL.indexCount, GL_UNSIGNED_INT,nullptr);
	glBindVertexArray(0);

	//glDepthMask(GL_TRUE);
	glDepthFunc(GL_LESS); // 恢复默认设置
}

void ForwardRenderer::renderModel(ModelObject& modelObj) {
	glm::mat4 model = glm::mat4(1.0f);  // 单位矩阵
	model = glm::rotate(model, glm::radians(60.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	pipelineState->sp->setMat4("model", model);
	//pipelineState->sp->setMat4("model", modelObj.getModelMatrix());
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
		TextureGL* textureGL = resourceManager->getTextureGL(textures[i]);
		Texture* texture = resourceManager->getTexture(textures[i]);
		glActiveTexture(GL_TEXTURE0 + i); // 激活指定的纹理单元
		std::string number;
		TextureType type = texture->type;
		number = std::to_string(num[static_cast<int>(type)]++);

		glBindTexture(GL_TEXTURE_2D, textureGL->textureGLId);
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
