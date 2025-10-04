#include "MeshManager.h"

Mesh* MeshManager::getMeshById(uint32_t id) {
	auto it = meshIdMap.find(id);
	if (it != meshIdMap.end()) {
		return it->second.get();
	}
	else {
		return nullptr;
	}
}

Mesh* MeshManager::getMeshByPath(std::string path) {
	auto it = meshPathMap.find(path);
	if (it != meshPathMap.end()) {
		return meshIdMap[it->second].get();
	}
	else {
		return nullptr;
	}
}

Mesh* MeshManager::getMeshByName(std::string name) {
	auto it = meshNameMap.find(name);
	if (it != meshNameMap.end()) {
		return meshIdMap[it->second].get();
	}
	else {
		return nullptr;
	}
}


uint32_t MeshManager::registerMesh(std::shared_ptr<Mesh> mesh) {
	auto it = meshPathMap.find(mesh->path);
	if (mesh->path!=""&&it != meshPathMap.end()) {
		return it->second;
	}
	else {
		mesh->id = nextId;
		meshIdMap[nextId] = mesh;
		meshPathMap[mesh->path] = mesh->id;
		meshNameMap[mesh->name] = mesh->id;
		return nextId++;
	}
}