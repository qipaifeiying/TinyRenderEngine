#pragma once
#include <vector>
#include <string>
#include "Mesh.h"

struct SkyBoxCubeMesh :public Mesh{
	SkyBoxCubeMesh():Mesh() {
		name = "skyBox";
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
};


class Cubemap {
public:
    uint32_t id;
    std::string name;
    std::string path;

	bool isHDR = false;
    //天空盒纹理图片名
    std::vector<std::string> texture_faces = { "right.jpg","left.jpg","top.jpg","bottom.jpg","front.jpg","back.jpg" };
    std::vector<uint32_t> textures;
};
