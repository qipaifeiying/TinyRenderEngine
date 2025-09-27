#include "RenderContext.h"

RenderContext::RenderContext(ShaderManager* shaderManager,Camera*camera) : shaderManager(shaderManager),camera(camera){

}

bool RenderContext::switchShaderProgram(const std::string& name) {
    shaderProgramId = shaderManager->getShaderProgram(name).Program;
    return true;
}

void RenderContext::useShaderProgram(const std::string& name) {
    ShaderProgram sp= shaderManager->getShaderProgram(name);
    shaderProgramId = sp.Program;
    sp.use();
}

void RenderContext::useShaderProgram() {
    shaderManager->getShaderProgram(shaderProgramId).use();
}

void RenderContext::setMat4(std::string name, glm::mat4 mat) {

}