#include "PipelineState.h"

PipelineState::PipelineState(){
    primitive = Primitive::TRIANGLE;
    skyBoxsp = nullptr;
    sp = nullptr;
}

PipelineState::PipelineState(Camera*camera,Primitive mode) : camera(camera){
    primitive = mode;
    skyBoxsp = nullptr;
    sp = nullptr;
}

void PipelineState::setShaderProgram(ShaderProgram* sp) {
    this->sp = sp;
}
void PipelineState::setCamera(Camera* camera) {
    this->camera = camera;
}
void PipelineState::setPrimitive(Primitive mode) {
    primitive = mode;
}
void PipelineState::useShaderProgram() {
    sp->use();
}

void PipelineState::setMat4(std::string name, glm::mat4 mat) {
    sp->setMat4(name, mat);
}

void PipelineState::setVec3(const std::string& name, const glm::vec3& value) const {
    sp->setVec3(name, value);
}

void PipelineState::setFloat(const std::string& name, float value) const {
    sp->setFloat(name, value);
}
void PipelineState::setInt(const std::string& name, int value) const {
    sp->setInt(name, value);
}
