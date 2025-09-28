#include "ResourceManager.h"

ResourceManager::ResourceManager() {
	cpuResourceManager = std::make_shared<CPUResourceManager>();
	gpuResourceManager = std::make_shared<GPUResourceManager>();
	shaderManager = std::make_shared<ShaderManager>();
}
//ResourceManager::ResourceManager(std::shared_ptr<CPUResourceManager> crm,std::shared_ptr<GPUResourceManager> grm):
//	cpuResourceManager(crm),gpuResourceManager(grm) {}

const std::shared_ptr<CPUResourceManager>& ResourceManager::getCpuResourceManager() {
	return cpuResourceManager;
}

const std::shared_ptr<GPUResourceManager>& ResourceManager::getGpuResourceManager() {
	return gpuResourceManager;
}

const ShaderManager& ResourceManager::getShaderManager() {
	return *shaderManager;
}


const Shader& ResourceManager::getShader(uint32_t id) {
	return shaderManager->getShader(id);
}

uint32_t ResourceManager::loadShaderFromFile(ShaderType type, std::string path) {
	return shaderManager->loadShaderFromFile(type, path);
}

ShaderProgram* ResourceManager::createShaderProgram(std::string name) {
	return shaderManager->createShaderProgram(name).get();
}

uint32_t ResourceManager::uploadMesh(uint32_t meshId, GLenum usage, bool isfull) {
    gpuResourceManager->getMeshGL(meshId);

    gpuResourceManager->uploadMesh(meshId);
    std::shared_ptr<Mesh> mesh = cpuResourceManager->getMesh(meshId);
    if (!mesh) {
        std::cerr << "Mesh not found in CPUResourceManager: ID " << meshId << std::endl;
        return MeshGL();
    }
    std::shared_ptr<MeshGL> meshGL = std::make_shared<MeshGL>();
    meshGLMap[mesh->id] = meshGL;

    GLuint vao, vbo, ebo;

    vbo = createVBO(*mesh);
    ebo = createEBO(*mesh);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    // 根据网格属性设置顶点属性指针
    if (isfull) {
        setVertexAttribFull();
    }
    else {
        setVertexAttrib(*mesh);
    }

    glBindVertexArray(0); // 解绑VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);   // 解绑vbo
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); // 解绑ebo

    meshGL->vao = vao;
    meshGL->vbo = vbo;
    meshGL->ebo = ebo;
    meshGL->indexCount = mesh->getIndexCount();
    meshGL->vertexCount = mesh->getVertexCount();
    meshGL->id = mesh->id;
    return *meshGL;
}