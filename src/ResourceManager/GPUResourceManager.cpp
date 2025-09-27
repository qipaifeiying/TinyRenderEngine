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
    if (mesh.hasColor) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
        attribIndex++;
    }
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


const MeshGL& GPUResourceManager::uploadMesh(uint32_t meshId, GLenum usage, bool isfull) {
    if (meshGLMap.find(meshId) != meshGLMap.end()) {
        std::cout << "Mesh already uploaded to GPU Id: " << meshId << std::endl;
        return MeshGL();
    }
	std::shared_ptr<Mesh> mesh = cpuResourceManager->getMesh(meshId);
    if (!mesh) {
        std::cerr << "Mesh not found in CPUResourceManager: ID " << meshId << std::endl;
        return MeshGL();
	}
	std::shared_ptr<MeshGL> meshGL = std::make_shared<MeshGL>();
    meshGLMap[mesh->id] = meshGL;

    GLuint vao,vbo,ebo;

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
	meshGL->indexCount = static_cast<int>(mesh->indices.size());

	return *meshGL;
}

const MeshGL& GPUResourceManager::getMeshGL(uint32_t id) {
	auto it = meshGLMap.find(id);
	return *it->second;
}
bool GPUResourceManager::removeMeshGL(uint32_t id) {
	auto it = meshGLMap.find(id);
	if (it != meshGLMap.end()) {
		it->second->destroy();
		meshGLMap.erase(it);
		return true;
	}
	return false;
}