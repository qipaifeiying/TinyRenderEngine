#include "CPUResourceManager.h"

std::shared_ptr<Mesh> CPUResourceLoader::loadMeshFromFile(const std::string& path) {
    std::shared_ptr<Mesh> loadmesh = std::make_shared<Mesh>();

    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path,
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
        aiProcess_FlipUVs |
        aiProcess_CalcTangentSpace
    );

    if (!scene || !scene->HasMeshes()) {
        std::cerr << "Failed to load mesh: " << path << std::endl;
        return nullptr;
    }

    aiMesh* mesh = scene->mMeshes[0]; // 取第一个网格

    std::vector<Vertex> vertices(mesh->mNumVertices);

    loadmesh->hasNormal = mesh->HasNormals();
    loadmesh->hasTexCoord = mesh->HasTextureCoords(0);
    loadmesh->hasTangent = mesh->HasTangentsAndBitangents();
    loadmesh->hasBiTangent = mesh->HasTangentsAndBitangents();
    loadmesh->hasColor = mesh->HasVertexColors(0);
    // 顶点
    for (unsigned int i = 0; i < mesh->mNumVertices; ++i) {
        vertices[i].position = glm::vec3(
            mesh->mVertices[i].x,
            mesh->mVertices[i].y,
            mesh->mVertices[i].z
        );

        if (loadmesh->hasNormal)
            vertices[i].normal = glm::vec3(
                mesh->mNormals[i].x,
                mesh->mNormals[i].y,
                mesh->mNormals[i].z
            );

        if (loadmesh->hasTexCoord)
            vertices[i].texCoord = glm::vec2(
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y
            );

        if (loadmesh->hasTangent) {
            vertices[i].tangent = glm::vec3(
                mesh->mTangents[i].x,
                mesh->mTangents[i].y,
                mesh->mTangents[i].z
            );
            vertices[i].biTangent = glm::vec3(
                mesh->mBitangents[i].x,
                mesh->mBitangents[i].y,
                mesh->mBitangents[i].z
            );
        }
        if (loadmesh->hasColor) {
            aiColor4D c = mesh->mColors[0][i];
            vertices[i].color = glm::vec4(c.r, c.g, c.b, c.a);
        }
    }

    // 索引
    std::vector<unsigned int> indices;
    for (unsigned int i = 0; i < mesh->mNumFaces; ++i) {
        aiFace face = mesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; ++j) {
            indices.push_back(face.mIndices[j]);
        }
    }

    loadmesh->vertices = vertices;
    loadmesh->indices = indices;

    return loadmesh;
}

uint32_t MeshManager::loadMesh(const std::string& path) {
    std::string absolutePath = getAbsolutePath(path);
    std::string relativePath = getRelativePath(path);
    if (meshPathMap.find(absolutePath) != meshPathMap.end()) {
        std::cerr << "Mesh already loaded: " << absolutePath << std::endl;
        return -1;
    }
    std::shared_ptr<Mesh> mesh = CPUResourceLoader::loadMeshFromFile(absolutePath);
    if (mesh) {
        mesh->path = relativePath;
        mesh->name = getFilenameWithoutExtension(absolutePath);

        return registerMesh(mesh);
    }
}

uint32_t MeshManager::registerMesh(std::shared_ptr<Mesh> mesh) {
    if (nextId == UINT32_MAX) {
        std::cerr << "Maximum mesh ID reached." << std::endl;
        return -1;
    }
    meshIdMap[nextId] = mesh;
    mesh->id = nextId;
    meshPathMap[mesh->path] = nextId;

    return nextId++;
}

std::shared_ptr<Texture> CPUResourceLoader::loadTextureFromFile(const std::string& path) {
    return nullptr;
}
std::shared_ptr<Material> CPUResourceLoader::loadMaterialFromFile(const std::string& path) {
	return nullptr;
}


uint32_t CPUResourceManager::loadMesh(const std::string& path) {
	return meshManager->loadMesh(path);
}
std::shared_ptr<Mesh> CPUResourceManager::getMesh(uint32_t id) {
	return meshManager->getMesh(id);
}
uint32_t CPUResourceManager::loadMaterial(const std::string& path) {
    return -1;
}
