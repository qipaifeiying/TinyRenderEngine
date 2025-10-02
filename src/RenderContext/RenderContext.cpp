#include "RenderContext.h"

RenderContext::RenderContext(){
    primitive = Primitive::TRIANGLE;
}

RenderContext::RenderContext(ShaderProgram* sp,Camera*camera,Primitive mode) : sp(sp),camera(camera){
    primitive = mode;
}

void RenderContext::setShaderProgram(ShaderProgram* sp) {
    this->sp = sp;
}
void RenderContext::setCamera(Camera* camera) {
    this->camera = camera;
}
void RenderContext::setPrimitive(Primitive mode) {
    primitive = mode;
}
void RenderContext::useShaderProgram() {
    sp->use();
}

void RenderContext::setMat4(std::string name, glm::mat4 mat) {
    sp->setMat4(name, mat);
}
void RenderContext::setVec3(const std::string& name, const glm::vec3& value) const {
    sp->setVec3(name, value);
}

void RenderContext::setFloat(const std::string& name, float value) const {
    sp->setFloat(name, value);
}
void RenderContext::setInt(const std::string& name, int value) const {
    sp->setInt(name, value);
}
