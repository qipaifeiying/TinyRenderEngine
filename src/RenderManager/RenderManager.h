#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"
#include "SceneManager/SceneManager.h"

class Buffer {
public:
	GLuint id;
	int size; 
	GLenum bufferType; // GL_ARRAY_BUFFER, GL_ELEMENT_ARRAY_BUFFER, etc.
	Buffer() : id(0), bufferType(0) {}
	virtual void create(const void* data, GLenum usage)=0;
	virtual void create(const Mesh& mesh, GLenum usage)=0;
	virtual void bind();
	virtual void unbind();
	virtual void destroy();
};

class VertexBuffer : public Buffer {
public:
	VertexBuffer() { bufferType = GL_ARRAY_BUFFER; id = 0; size = 0; }
	void create(const void* data, GLenum usage) override {};
	void create(const Mesh& mesh, GLenum usage) override;
	void createFull(const Mesh& mesh, GLenum usage);
};

class IndexBuffer : public Buffer {
public:

	IndexBuffer() { bufferType = GL_ELEMENT_ARRAY_BUFFER; id = 0; size = 0; }
	void create(const void* data, GLenum usage) override {};
	void create(const Mesh& mesh, GLenum usage) override;
};

class MeshGL {
public:
	GLuint vao;
	VertexBuffer vertexBuffer;
	IndexBuffer indexBuffer;
	MeshGL() {}
	MeshGL(const Mesh& mesh){
		vertexBuffer.create(mesh,  GL_STATIC_DRAW);
		indexBuffer.create(mesh, GL_STATIC_DRAW);
	}
	bool bind() {
		glBindVertexArray(vao);
		vertexBuffer.bind();
		indexBuffer.bind();
		return true;
	}
	void unbind() {
		vertexBuffer.unbind();
		indexBuffer.unbind();
		glBindVertexArray(0);
	}
	void destroy() {
		vertexBuffer.destroy();
		indexBuffer.destroy();
	}
	void drawMesh() {
		glDrawElements(GL_TRIANGLES, indexBuffer.size, GL_UNSIGNED_INT, 0);
	}
	void drawPoints() {
		glDrawArrays(GL_POINTS, 0, vertexBuffer.size);
	}
};

class LightGL {

};
class RenderPass {

};

class RenderPipeline {
	std::vector<RenderPass> passes;
};

class RenderManager {
	std::shared_ptr<SceneManager> sceneManager;
public:
	RenderManager(std::shared_ptr<SceneManager> sceneMgr) : sceneManager(sceneMgr) {}
	void renderScene();
private:
	void buildDrawCalls();
};
