#include "RenderManager.h"

void Buffer::bind() {
    // 如果没有存储 type，每次绑定都要传入
    glBindBuffer(bufferType, id);
}

void Buffer::unbind() {
    glBindBuffer(bufferType, 0);
}

void Buffer::destroy() {
    if (id != 0) {
        glDeleteBuffers(1, &id);
        id = 0;
    }
}

void VertexBuffer::create(const Mesh& mesh, GLenum usage) {
    // OpenGL 缓冲
    glGenBuffers(1, &id);
    
    const auto& vertices = mesh.vertices;
    size = vertices.size();
    glBindBuffer(bufferType, id);
    glBufferData(bufferType, vertices.size() * sizeof(Vertex), vertices.data(), usage);

    // 绑定顶点属性
    GLuint attribIndex = 0;
    // 位置
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    attribIndex++;

    if (mesh.hasNormal) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
        attribIndex++;
    }

    if (mesh.hasTexCoord) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
        attribIndex++;
    }

    if (mesh.hasTangent) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
        attribIndex++;
    }
    if (mesh.hasBiTangent) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, biTangent));
        attribIndex++;
    }
    if(mesh.hasColor) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
        attribIndex++;
	}
	glBindBuffer(bufferType, 0); // 解绑
}
void VertexBuffer::createFull(const Mesh& mesh, GLenum usage) {
    // OpenGL 缓冲
    glGenBuffers(1, &id);

    const auto& vertices = mesh.vertices;
    size = vertices.size();
    glBindBuffer(bufferType, id);
    glBufferData(bufferType, vertices.size() * sizeof(Vertex), vertices.data(), usage);

    // 绑定顶点属性
    GLuint attribIndex = 0;
    // 位置
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    attribIndex++;

    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    attribIndex++;


    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    attribIndex++;

    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
    attribIndex++;

    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, biTangent));
    attribIndex++;

    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    attribIndex++;

    glBindBuffer(bufferType, 0); // 解绑
}

void IndexBuffer::create(const Mesh& mesh, GLenum usage) {
	size = mesh.indices.size();
    glBindBuffer(bufferType, id);
    glBufferData(bufferType, size * sizeof(uint32_t), mesh.indices.data(), usage);
	glBindBuffer(bufferType, 0); // 解绑
}
void RenderManager::renderScene() {
	std::shared_ptr<Scene> scene = sceneManager->getCurrentScene();
    if (!scene) {
        std::cerr << "No scene to render!" << std::endl;
        return;
    }
}

void RenderManager::buildDrawCalls() {

}
