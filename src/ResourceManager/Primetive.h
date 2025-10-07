#pragma once
#include "Mesh.h"
// 单位立方体
struct Cube: public Mesh{
	Cube() :Mesh() {
		name = "Cube";
		vertices = std::vector<Vertex>(8);
		vertices[0].position = glm::vec3(-1.0f, 1.0f, -1.0f);
		vertices[1].position = glm::vec3(-1.0f, -1.0f, -1.0f);
		vertices[2].position = glm::vec3(1.0f, -1.0f, -1.0f);
		vertices[3].position = glm::vec3(1.0f, 1.0f, -1.0f);
		vertices[4].position = glm::vec3(-1.0f, 1.0f, 1.0f);
		vertices[5].position = glm::vec3(-1.0f, -1.0f, 1.0f);
		vertices[6].position = glm::vec3(1.0f, -1.0f, 1.0f);
		vertices[7].position = glm::vec3(1.0f, 1.0f, 1.0f);
		indices = {
			// 后 face
			0, 1, 2,
			2, 3, 0,
			// 左 face
			4, 5, 1,
			1, 0, 4,
			// right face
			3, 2, 6,
			6, 7, 3,
			// front face
			5, 4, 7,
			7, 6, 5,
			// top face
			4, 0, 3,
			3, 7, 4,
			// bottom face
			1, 5, 6,
			6, 2, 1
		};
	}
	const int& getVertexCount() { return vertices.size(); }
	const int& getIndexCount() { return indices.size(); }
};
// 单位四边形
struct Quad:public Mesh {
	Quad() {
		name = "Quad";
		vertices = std::vector<Vertex>(4);
		vertices[0].position = glm::vec3(-1.0f, 1.0f, 0.0f);
		vertices[1].position = glm::vec3(-1.0f, -1.0f, 0.0f);
		vertices[2].position = glm::vec3(1.0f, 1.0f, 0.0f);
		vertices[3].position = glm::vec3(1.0f, -1.0f, 0.0f);
		vertices[0].texCoord = glm::vec2(0.0f, 1.0f);
		vertices[1].texCoord = glm::vec2(0.0f, 0.0f);
		vertices[2].texCoord = glm::vec2(1.0f, 1.0f);
		vertices[3].texCoord = glm::vec2(1.0f, 0.0f);
		indices = { 0,1,2,2,1,3 };
		hasTexCoord = true;
	}
	const int& getVertexCount() { return vertices.size(); }
	const int& getIndexCount() { return indices.size(); }
};