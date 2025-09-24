#include "RenderManager.h"

void Buffer::create(GLenum bufferType, const void* data, int size, GLenum usage) {



}
void Buffer::create(GLenum bufferType, const Mesh& mesh, int size, GLenum usage) {
    // OpenGL 缓冲
    glGenBuffers(1, &id);

    glBindBuffer(bufferType, id);
    glBufferData(bufferType, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, meshGL.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    meshGL.indexCount = static_cast<GLsizei>(indices.size());

    // 绑定顶点属性
    GLuint attribIndex = 0;
    // 位置
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    attribIndex++;

    if (hasNormal) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
        attribIndex++;
    }

    if (hasTexCoord) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
        attribIndex++;
    }

    if (hasTangent) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
        attribIndex++;
    }

    glBindVertexArray(0);
}
void Buffer::bind(GLenum target) {

}
void Buffer::unbind(GLenum target) {

}
void Buffer::destroy() {

}