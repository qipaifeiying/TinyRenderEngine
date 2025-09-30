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
    glBindBuffer(GL_ARRAY_BUFFER, 0); // 解绑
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

    //// 绑定纹理
    //unsigned int diffuseNr = 1;
    //unsigned int specularNr = 1;
    //unsigned int normalNr = 1;
    //unsigned int heightNr = 1;
    //std::vector<std::shared_ptr<Texture>> textures = mesh->textures;
    //for (unsigned int i = 0; i < textures.size(); i++)
    //{
    //    glActiveTexture(GL_TEXTURE0 + i); // active proper texture unit before binding
    //    // retrieve texture number (the N in diffuse_textureN)
    //    std::string number;
    //    TextureType type = textures[i]->type;
    //    if (type == TextureType::DIFFUSE)
    //        number = std::to_string(diffuseNr++);
    //    else if (type == TextureType::DIFFUSE)
    //        number = std::to_string(specularNr++); // transfer unsigned int to string
    //    else if (type == TextureType::DIFFUSE)
    //        number = std::to_string(normalNr++); // transfer unsigned int to string
    //    else if (type == TextureType::DIFFUSE)
    //        number = std::to_string(heightNr++); // transfer unsigned int to string

    //    // now set the sampler to the correct texture unit
    //    glUniform1i(glGetUniformLocation(shader.ID, (name + number).c_str()), i);
    //    // and finally bind the texture
    //    glBindTexture(GL_TEXTURE_2D, textures[i]->id);
    //}

    glBindVertexArray(0); // 解绑VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);   // 解绑vbo
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); // 解绑ebo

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