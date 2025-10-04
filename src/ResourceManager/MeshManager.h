#pragma once

#include <unordered_map>
#include <string>
#include <glm/glm.hpp>
#include <memory>
#include "Mesh.h"


class MeshManager {
    std::unordered_map<uint32_t, std::shared_ptr<Mesh>> meshIdMap;
    std::unordered_map<std::string, uint32_t> meshPathMap;
    std::unordered_map<std::string, uint32_t> meshNameMap;
    uint32_t nextId = 0;
public:

    Mesh* getMeshById(uint32_t id);
    Mesh* getMeshByPath(std::string path);
    Mesh* getMeshByName(std::string name);

    //uint32_t loadMesh();
    uint32_t registerMesh(std::shared_ptr<Mesh>);
};