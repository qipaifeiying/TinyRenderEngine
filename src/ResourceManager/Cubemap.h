#pragma once
#include <vector>
#include <string>
#include "Mesh.h"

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
