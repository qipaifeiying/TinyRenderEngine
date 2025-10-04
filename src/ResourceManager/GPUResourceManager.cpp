#include "GPUResourceManager.h"

void MeshGL::destroy() {
    if (vbo != 0) {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }
    if (ebo != 0) {
		glDeleteBuffers(1, &ebo);
		ebo = 0;
    }
    if (vao != 0) {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
	}
    LOG_DEBUG("MeshGL destroy!");
}

void GPUResourceManager::setVertexAttribFull() {
    // 绑定顶点属性
    GLuint attribIndex = 0;
    // 位置
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    attribIndex++;

    //法线
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    attribIndex++;

    //颜色
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    attribIndex++;

    //纹理
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    attribIndex++;
    //切线
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
    attribIndex++;
    //副切线
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, biTangent));
    attribIndex++;

}

void GPUResourceManager::setVertexAttrib(const Mesh& mesh) {
    // 绑定顶点属性
    GLuint attribIndex = 0;
    // 位置
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    attribIndex++;

    if (mesh.hasNormal) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    }
    else {
        glDisableVertexAttribArray(attribIndex);
    }
    attribIndex++;

    if (mesh.hasColor) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    }
    else {
        glDisableVertexAttribArray(attribIndex);

    }
    attribIndex++;

    if (mesh.hasTexCoord) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    }
    else {
        glDisableVertexAttribArray(attribIndex);
    }
    attribIndex++;

    if (mesh.hasTangent) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
    }
    else {
        glDisableVertexAttribArray(attribIndex);
    }
    attribIndex++;

    if (mesh.hasBiTangent) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, biTangent));
    }
    else {
        glDisableVertexAttribArray(attribIndex);
    }
    attribIndex++;

}

GLuint GPUResourceManager::createVBO(const Mesh& mesh, GLenum usage) {
    // OpenGL 缓冲
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(Vertex), mesh.vertices.data(), usage);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    return vbo;
}

GLuint GPUResourceManager::createEBO(const Mesh& mesh, GLenum usage) {
    GLuint ebo;
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices.size() * sizeof(uint32_t), mesh.indices.data(), usage);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); // 解绑
    return ebo;
}

GLuint GPUResourceManager::uploadMesh(Mesh* mesh, GLenum usage, bool isfull) {

    if (!mesh) {
        LOG_ERROR("Mesh not found in CPUResourceManager");
        //std::cerr << "Mesh not found in CPUResourceManager: ID " << mesh->id << std::endl;
        return UINT32_MAX;
    }

    std::shared_ptr<MeshGL> meshGL = std::make_shared<MeshGL>();
    meshGLIdMap[mesh->id] = meshGL;

    GLuint vao, vbo, ebo;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    vbo = createVBO(*mesh,usage);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    ebo = createEBO(*mesh,usage);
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
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    meshGL->vao = vao;
    meshGL->vbo = vbo;
    meshGL->ebo = ebo;
    meshGL->indexCount = mesh->getIndexCount();
    meshGL->vertexCount = mesh->getVertexCount();
    meshGL->id = mesh->id;


    return mesh->id;
}

const MeshGL& GPUResourceManager::getMeshGL(uint32_t id) {
	auto it = meshGLIdMap.find(id);
    if(it!=meshGLIdMap.end())
	return *it->second;

    return MeshGL();
}

bool GPUResourceManager::removeMeshGL(uint32_t id) {
	auto it = meshGLIdMap.find(id);
	if (it != meshGLIdMap.end()) {
		it->second->destroy();
        meshGLIdMap.erase(it);
		return true;
	}
	return false;
}

TextureGL* GPUResourceManager::getTextureGL(uint32_t id) {
    auto it = textureGLIdMap.find(id);
    if (it != textureGLIdMap.end())
        return it->second.get();

    return nullptr;
}

GLuint GPUResourceManager::createTexture() {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    return textureID;
}

void GPUResourceManager::configTexture() {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}
uint32_t GPUResourceManager::uploadTexture(Texture* texture)
{
    if (textureGLIdMap.find(texture->id) != textureGLIdMap.end()) {
        return texture->id;
    }
    if (textureGLPathMap.find(texture->path) != textureGLPathMap.end()) {
        auto textureGL = textureGLIdMap[textureGLPathMap[texture->path]];
        textureGLIdMap[texture->id] = textureGL;
        return texture->id;
    }
    std::shared_ptr<TextureGL> textureGL = std::make_shared<TextureGL>();

    textureGLIdMap[texture->id] = textureGL;
    textureGLPathMap[texture->path] = texture->id;
    
    unsigned int textureID = createTexture();
    
    GLenum format;
    if (texture->nrComponents == 1)
        format = GL_RED;
    else if (texture->nrComponents == 3)
        format = GL_RGB;
    else if (texture->nrComponents == 4)
        format = GL_RGBA;

    glBindTexture(GL_TEXTURE_2D, textureID);

    configTexture();

    //上传数据
    glTexImage2D(GL_TEXTURE_2D, 0, format, texture->width, texture->height, 0, format, GL_UNSIGNED_BYTE, texture->data.get());
    glGenerateMipmap(GL_TEXTURE_2D);

    //stbi_image_free(texture->data);

    textureGL->textureId = texture->id;
    textureGL->textureGLId = textureID;
    //textureGL->name = texture->name;
    //textureGL->type = texture->type;

    return textureID;
}
uint32_t GPUResourceManager::uploadCubemap(std::vector<Texture*> textures) {
    uint32_t textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    GLenum format;
    if (textures[0]->nrComponents == 1)
        format = GL_RED;
    else if (textures[0]->nrComponents == 3)
        format = GL_RGB;
    else if (textures[0]->nrComponents == 4)
        format = GL_RGBA;

    for (int i = 0; i < textures.size(); i++) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
            0, format, textures[i]->width, textures[i]->height, 0, format, GL_UNSIGNED_BYTE, textures[i]->data.get()
        );
    }
    
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    cubemapId = textureID;

    return textureID;
}
uint32_t GPUResourceManager::getCubemapGL() {
    return cubemapId;
}