#include "ModelManager.h"

uint32_t TextureManager::getTextureByPath(std::string path) {
    auto it = texturePathMap.find(path);
    if (it == texturePathMap.end()) {
        return UINT32_MAX;
    }
    return it->second;
}
uint32_t TextureManager::addTexture(std::shared_ptr<Texture> tmgr) {
    textureIdMap[tmgr->id] = tmgr;
    texturePathMap[tmgr->path] = tmgr->id;
    return tmgr->id;
}

std::vector<std::shared_ptr<Mesh>>& Model::getMeshes() {
    return meshes;
}

Model::Model() {}

ModelManager::ModelManager() {}
// 创建模型，返回模型ID
uint32_t ModelManager::createModel(std::vector<uint32_t> meshIds, std::vector<uint32_t> textureIds) {
    auto model = std::make_shared<Model>();
    return registerModel(model);
}

uint32_t ModelManager::registerModel(std::shared_ptr<Model> model) {
    if (nextId == UINT32_MAX) {
        LOG_ERROR("Maximum model ID reached.");
        return UINT32_MAX;
    }
    modelIdMap[nextId] = model;
    model->id = nextId;
    modelPathMap[model->path] = nextId;
    modelNameMap[model->name] = nextId;
    return nextId++;
}

void ModelManager::removeModel(uint32_t id) {
    auto it = modelIdMap.find(id);
    if (it == modelIdMap.end()) {
        return;
    }
    modelNameMap.erase(modelNameMap.find(it->second->name));
    modelPathMap.erase(modelPathMap.find(it->second->path));
    modelIdMap.erase(it);
}

std::shared_ptr<Model> ModelManager::getModel(uint32_t id) {
    auto it = modelIdMap.find(id);
    if (it != modelIdMap.end()) {
        return it->second;
    }
    return nullptr;
}
std::shared_ptr<Model> ModelManager::getModelByName(std::string name) {
    auto it = modelNameMap.find(name);
    if (it != modelNameMap.end()) {
        return modelIdMap[it->second];
    }
    return nullptr;
}
std::shared_ptr<Model> ModelManager::getModelByPath(std::string path) {
    auto it = modelPathMap.find(path);
    if (it != modelPathMap.end()) {
        return modelIdMap[it->second];
    }
    return nullptr;
}

uint32_t ModelManager::loadModel(std::string const& path)
{
    // read file via ASSIMP
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) // if is Not Zero
    {
        LOG_ERROR("ERROR::ASSIMP:: {}", importer.GetErrorString());
        //std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return UINT32_MAX;
    }

    std::shared_ptr<Model> model = std::make_shared<Model>();
    processNode(model, scene->mRootNode, scene);
    uint32_t id = registerModel(model);
    return id;
}

void ModelManager::processNode(std::shared_ptr<Model> model,aiNode* node, const aiScene* scene)
{
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        // 子节点只包含scene存储的mesh的id
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        model->getMeshes().push_back(processMesh(mesh, scene));
    }
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processNode(model,node->mChildren[i], scene);
    }
}

std::shared_ptr<Mesh> ModelManager::processMesh(aiMesh* mesh, const aiScene* scene)
{
    std::shared_ptr<Mesh> loadmesh = std::make_shared<Mesh>();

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

    // process materials
    aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
    // we assume a convention for sampler names in the shaders. Each diffuse texture should be named
    // as 'texture_diffuseN' where N is a sequential number ranging from 1 to MAX_SAMPLER_NUMBER. 
    // Same applies to other texture as the following list summarizes:
    // diffuse: texture_diffuseN
    // specular: texture_specularN
    // normal: texture_normalN

    std::vector<uint32_t> textures;
    // 1. diffuse maps 漫反射贴图
    std::vector<uint32_t> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE);
    textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
    // 2. specular maps 镜面反射贴图
    std::vector<uint32_t> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR);
    textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
    // 3. normal maps 法线贴图
    std::vector<uint32_t> normalMaps = loadMaterialTextures(material, aiTextureType_HEIGHT);
    textures.insert(textures.end(), normalMaps.begin(), normalMaps.end());
    // 4. height maps 高度贴图
    std::vector<uint32_t> heightMaps = loadMaterialTextures(material, aiTextureType_AMBIENT);
    textures.insert(textures.end(), heightMaps.begin(), heightMaps.end());

    loadmesh->vertices = vertices;
    loadmesh->indices = indices;
    loadmesh->textures = textures;

    return loadmesh;
}

std::vector<std::shared_ptr<Texture>> ModelManager::loadMaterialTextures(aiMaterial* mat, aiTextureType type)
{
    std::vector<std::shared_ptr<Texture>> textures;
    for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
    {
        aiString str;
        mat->GetTexture(type, i, &str);

        uint32_t id = textureManager->getTextureByPath(str.C_Str());
        if (id != UINT32_MAX) {
            std::shared_ptr<Texture> texture;
            texture->id = TextureFromFile(str.C_Str());
            switch (type) {
            case aiTextureType_DIFFUSE:
                texture->type = TextureType::DIFFUSE;
                texture->name = "texture_diffuse";
                break;
            case aiTextureType_SPECULAR:
                texture->type = TextureType::SPECULAR;
                texture->name = "texture_specular";
                break;
            case aiTextureType_HEIGHT:
                texture->type = TextureType::HEIGHT;
                texture->name = "texture_normal";
                break;
            case aiTextureType_AMBIENT:
                texture->type = TextureType::NORMAL;
                texture->name = "texture_height";
                break;
            default:
                LOG_ERROR("TextureType 出现意外值");
            }
            texture->path = str.C_Str();
            textures.push_back(texture);
            textureManager->addTexture(texture);
        }
    }
    return textures;
}

uint32_t ModelManager::TextureFromFile(const std::string& path)
{
    std::string filename = getAbsolutePath(path);

    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}
