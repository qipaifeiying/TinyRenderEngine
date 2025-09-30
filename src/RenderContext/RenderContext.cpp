#include "RenderContext.h"

RenderContext::RenderContext(){

}

RenderContext::RenderContext(ShaderProgram* sp,Camera*camera) : sp(sp),camera(camera){

}

void RenderContext::setShaderProgram(ShaderProgram* sp) {
    this->sp = sp;
}
void RenderContext::setCamera(Camera* camera) {
    this->camera = camera;
}

void RenderContext::useShaderProgram() {
    sp->use();
}

void RenderContext::setMat4(std::string name, glm::mat4 mat) {
    sp->setMat4(name, mat);
}
