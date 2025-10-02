#include "ModelManager.h"


std::vector<uint32_t>& Model::getMeshes() {
    return meshes;
}

Model::Model() {}

ModelManager::ModelManager(TextureManager* tmgr,MeshManager* mmger):textureManager(tmgr),meshManager(mmger) {}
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

uint32_t ModelManager::loadModel(const std::string& path)
{
    // read file via ASSIMP
    Assimp::Importer importer;
    std::string absolutePath = getAbsolutePath(path);
    std::string directory = getParentPath(absolutePath);
    const aiScene* scene = importer.ReadFile(absolutePath, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) // if is Not Zero
    {
        LOG_ERROR("ERROR::ASSIMP:: {}", importer.GetErrorString());
        //std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return UINT32_MAX;
    }

    std::shared_ptr<Model> model = std::make_shared<Model>();
    processNode(model, directory,scene->mRootNode, scene);
    uint32_t id = registerModel(model);
    return id;
}

void ModelManager::processNode(std::shared_ptr<Model> model,std::string directory,aiNode* node, const aiScene* scene)
{
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        // assimp子节点只包含scene存储的mesh的id
        aiMesh* aimesh = scene->mMeshes[node->mMeshes[i]];
        std::shared_ptr<Mesh> mesh = processMesh(aimesh, directory, scene);
        uint32_t meshid = meshManager->registerMesh(mesh);

        model->getMeshes().push_back(meshid);
    }
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processNode(model, directory,node->mChildren[i], scene);
    }
}

std::shared_ptr<Mesh> ModelManager::processMesh(aiMesh* mesh, std::string directory, const aiScene* scene)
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
    std::vector<uint32_t> textures = loadMaterial(material,directory);


    loadmesh->vertices = vertices;
    loadmesh->indices = indices;
    loadmesh->textures = textures;

    return loadmesh;
}
//加载材质
std::vector<uint32_t> ModelManager::loadMaterial(aiMaterial* material,const std::string& directory) {
    // 为不同纹理指定采样名称
    // diffuse: texture_diffuseN
    // specular: texture_specularN
    // normal: texture_normalN

    // 遍历常用的纹理类型
    // 注意：aiTextureType枚举有很多值，这里列出常用的几种
    std::vector<std::pair<aiTextureType,std::string>> textureTypes = {
        {aiTextureType_DIFFUSE,"texture_diffuse"},          // 漫反射纹理
        {aiTextureType_SPECULAR,"texture_specular"},        // 高光纹理
        {aiTextureType_AMBIENT,"texture_ambient"},          // 环境光纹理
        {aiTextureType_EMISSIVE,"texture_emissive"},        // 自发光纹理
        {aiTextureType_HEIGHT,"texture_height"},            // 高度图（常作为法线纹理）
        {aiTextureType_NORMALS,"texture_normals"},          // 法线纹理
        {aiTextureType_SHININESS,"texture_shininess"},      // 光泽度纹理
        {aiTextureType_OPACITY,"texture_opacity"},          // 透明度纹理
        {aiTextureType_DISPLACEMENT,"texture_displacement"},// 位移纹理
        {aiTextureType_LIGHTMAP,"texture_lightmap"},        // 光照贴图
        {aiTextureType_REFLECTION,"texture_reflection"},    // 反射纹理
        //PBR材质
        {aiTextureType_BASE_COLOR,"texture_base_color"},                    //基础颜色纹理
        {aiTextureType_NORMAL_CAMERA,"texture_normal_camera"},              //法线纹理，基于相机空间
        {aiTextureType_EMISSION_COLOR,"texture_emission_color"},            //自发光颜色纹理
        {aiTextureType_METALNESS,"texture_metalness"},                      //金属度纹理
        {aiTextureType_DIFFUSE_ROUGHNESS,"texture_diffuse_roughness"},      //粗糙度纹理
        {aiTextureType_AMBIENT_OCCLUSION,"texture_ambient_occlusion"}       //环境光遮蔽纹理
    };
    
    std::set<uint32_t> textureSet;
    //std::vector<uint32_t> textures;
    for (int i = 0; i < textureTypes.size(); i++) {
        std::vector<uint32_t> tMaps = textureManager->loadMaterialTextures(material, directory, textureTypes[i].first,textureTypes[i].second);
        //textures.insert(textures.end(), tMaps.begin(), tMaps.end());
        textureSet.insert(tMaps.begin(), tMaps.end());
    }
    //textureSet.
    return std::vector<uint32_t>(textureSet.begin(),textureSet.end());
}
