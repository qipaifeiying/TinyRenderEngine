#include "TextureManager.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

//Texture::~Texture() {
//    if (data!=nullptr) {
//        stbi_image_free(data);
//        data = nullptr;
//        LOG_DEBUG("CPU端纹理数据被释放：{} ", path);
//    }
//}
Texture* TextureManager::getTextureByPath(std::string path) {
    auto it = texturePathMap.find(path);
    if (it == texturePathMap.end()) {
        return nullptr;
    }
    return textureIdMap[it->second].get();
}

Texture* TextureManager::getTextureById(uint32_t id) {
    auto it = textureIdMap.find(id);
    if (it == textureIdMap.end()) {
        return nullptr;
    }
    return textureIdMap[id].get();
}
uint32_t TextureManager::registerTexture(std::shared_ptr<Texture> tmgr) {
    if (nextId == UINT32_MAX) {
        LOG_ERROR("Maximum texture ID reached.");
        return UINT32_MAX;
    }
    textureIdMap[nextId] = tmgr;
    tmgr->id = nextId;
    texturePathMap[tmgr->path] = nextId;
    return nextId++;
}
uint32_t TextureManager::loadTexture(const std::string& path, aiTextureType type, std::string name,bool isFlip) {
    std::string filepath = getAbsolutePath(path);
    int width, height, nrComponents;
    stbi_set_flip_vertically_on_load(isFlip);

    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &nrComponents, 0);
    if (!data) {
        LOG_ERROR("load texture {} failed!", path);
        return UINT32_MAX;
    }
    if (static_cast<int>(type) >= static_cast<int>(TextureType::COUNT)) {
        LOG_ERROR("TEXTURE TYPE is invalid!");
        return UINT32_MAX;
    }
    std::shared_ptr<Texture> texture = std::make_shared<Texture>();
    texture->type = static_cast<TextureType>(type);
    texture->name = name;


    texture->path = filepath;

    texture->width = width;
    texture->height = height;
    texture->nrComponents = nrComponents;
    texture->data = std::shared_ptr<unsigned char>(data, [=](unsigned char* p) {
        stbi_image_free(p);
        LOG_DEBUG("CPU端纹理数据被释放：{} ", texture->path);
        });

    return registerTexture(texture);
}
uint32_t TextureManager::loadTexture(const std::string& path, TextureType type, std::string name,bool isFlip) {
    std::string filepath = getAbsolutePath(path);
    int width, height, nrComponents;
    
    stbi_set_flip_vertically_on_load(isFlip);
    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &nrComponents, 0);
    if (!data) {
        LOG_ERROR("load texture {} failed!", path);
        return UINT32_MAX;
    }
    std::shared_ptr<Texture> texture = std::make_shared<Texture>();
    texture->type = static_cast<TextureType>(type);
    texture->name = name;


    texture->path = filepath;

    texture->width = width;
    texture->height = height;
    texture->nrComponents = nrComponents;
    texture->data = std::shared_ptr<unsigned char>(data, [=](unsigned char* p) {
        stbi_image_free(p);
        LOG_DEBUG("CPU端纹理数据被释放：{} ", texture->path);
        });

    return registerTexture(texture);
}
uint32_t TextureManager::loadHDRTexture(const std::string& path, TextureType type, std::string name, bool isFlip) {
    std::string filepath = getAbsolutePath(path);
    int width, height, nrComponents;

    stbi_set_flip_vertically_on_load(isFlip);
    float* data = stbi_loadf(filepath.c_str(), &width, &height, &nrComponents, 0);
    //unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &nrComponents, 0);
    if (!data) {
        LOG_ERROR("load texture {} failed!", path);
        return UINT32_MAX;
    }
    std::shared_ptr<HDRTexture> hdrTexture = std::make_shared<HDRTexture>();
    hdrTexture->type = static_cast<TextureType>(type);
    hdrTexture->name = name;
    hdrTexture->path = filepath;
    hdrTexture->width = width;
    hdrTexture->height = height;
    hdrTexture->nrComponents = nrComponents;
    hdrTexture->data = std::shared_ptr<float>(data, [=](float* p) {
        stbi_image_free(p);
        LOG_DEBUG("CPU端纹理数据被释放：{} ", hdrTexture->path);
        });

    return registerTexture(hdrTexture);
}

std::vector<uint32_t> TextureManager::loadMaterialTextures(aiMaterial* material, std::string directory, aiTextureType type, std::string name) {
    std::vector<uint32_t> textures;
    for (unsigned int i = 0; i < material->GetTextureCount(type); i++)
    {
        aiString str;
        material->GetTexture(type, i, &str);
        std::string path = normalizePath(directory + "\\" + str.C_Str());
        Texture* texture = getTextureByPath(path);
        if (texture == nullptr) {
            textures.push_back(loadTexture(path, type, name));
        }
        else {
            if (static_cast<int>(texture->type) != static_cast<int>(type)) {
                std::shared_ptr<Texture> newTexture = std::make_shared<Texture>();
                newTexture->name = name;
                newTexture->type = static_cast<TextureType>(type);
                newTexture->path = texture->path;
                newTexture->data = texture->data;
                newTexture->width = texture->width;
                newTexture->height = texture->height;
                newTexture->nrComponents = texture->nrComponents;
                textures.push_back(registerTexture(newTexture));
            }
            else {
                textures.push_back(texture->id);
            }
        }
    }
    return textures;
}
void TextureManager::removeTexture(uint32_t id) {
    auto it = textureIdMap.find(id);
    if (it != textureIdMap.end()) {
        texturePathMap.erase(texturePathMap.find(it->second->path));
        textureIdMap.erase(it);
    }
}
