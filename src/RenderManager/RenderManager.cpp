#include "RenderManager.h"

//RenderManager::RenderManager(ResourceManager* resourceManager):resourceManager(resourceManager){
//	pipelineState = std::make_shared<PipelineState>();
//}

RenderManager::RenderManager(ResourceManager* resourceManager, Camera* camera) :resourceManager(resourceManager){
	pipelineState = std::make_shared<PipelineState>(camera);
}

bool RenderManager::startUp() {
	LOG_INFO("RenderManager Start UP");

	LOG_INFO("加载Shader");
	uint32_t s1 = resourceManager->loadShaderFromFile(ShaderType::VertexShader, std::string(PROJECT_ROOT_DIR) + "/shaders/PBR.vs");
	if (s1 == UINT32_MAX) {
		LOG_ERROR("{} shder 加载失败");
		return false;
	}
	uint32_t s2 = resourceManager->loadShaderFromFile(ShaderType::FragmentShader, std::string(PROJECT_ROOT_DIR) + "/shaders/PBR.fs");
	if (s2 == UINT32_MAX) {
		LOG_ERROR("{} shder 加载失败");
		return false;
	}

	LOG_INFO("链接ShaderProgram");
	uint32_t spid = resourceManager->createShaderProgram();
	ShaderProgram* sp = resourceManager->getShaderProgram(spid);

	sp->attachShader(resourceManager->getShader(s1));
	sp->attachShader(resourceManager->getShader(s2));

	if (!sp->link()) {
		return false;
	}

	//设置管线状态
	LOG_INFO("设置PipelineState");

	pipelineState->setPrimitive(Primitive::TRIANGLE);

	pipelineState->setShaderProgram(sp);

	//加载skybox shader
	std::string path = std::string(PROJECT_ROOT_DIR) + "/shaders/skyBox.vs";
	s1 = resourceManager->loadShaderFromFile(ShaderType::VertexShader, path);
	if (s1 == UINT32_MAX) {
		LOG_ERROR("Shader {} 加载失败", path);
		exit(1);
	}
	path = std::string(PROJECT_ROOT_DIR) + "/shaders/skyBox.fs";
	s2 = resourceManager->loadShaderFromFile(ShaderType::FragmentShader, path);
	if (s2 == UINT32_MAX) {
		LOG_ERROR("Shader {} 加载失败", path);
		exit(1);
	}

	LOG_INFO("链接skyBoxShaderProgram");
	spid = resourceManager->createShaderProgram("skyBox");
	pipelineState->skyBoxsp = resourceManager->getShaderProgram(spid);

	pipelineState->skyBoxsp->attachShader(resourceManager->getShader(s1));
	pipelineState->skyBoxsp->attachShader(resourceManager->getShader(s2));

	if (!pipelineState->skyBoxsp->link()) {
		LOG_ERROR("ShaderProgram {} 链接失败", pipelineState->skyBoxsp->name);
		exit(1);
	}
	pipelineState->skyBoxsp->use();

	pipelineState->skyBoxsp->setInt("skybox", 0);

	LOG_INFO("生成前向渲染器");

	renderer = std::make_shared<ForwardRenderer>(pipelineState.get(), resourceManager);

	return true;
}

void RenderManager::setPipelineState(PipelineState* pso) {
	pipelineState = std::shared_ptr<PipelineState>(pso);
}
//绑定用于绘制的帧缓冲，并清除颜色和深度缓冲
void RenderManager::bind() {
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
void RenderManager::clear() {
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void RenderManager::renderScene(Scene& scene) {

	//glm::mat4 view = camera->getViewMatrix();

	clear();
	renderer->render(scene);
	
}
