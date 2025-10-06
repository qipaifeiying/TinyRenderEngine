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
