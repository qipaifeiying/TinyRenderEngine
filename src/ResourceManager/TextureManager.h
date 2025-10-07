#pragma once
#include <unordered_map>
#include <string>
#include <memory>
#include "Logger/Logger.h"
#include <assimp/scene.h>
#include "Utils/StringUtils.h"
//#include "stb_image.h"


//注意，枚举类型值从1开始
enum struct TextureType : int {
    DIFFUSE=1,        // 漫反射纹理
    SPECULAR,       // 高光纹理
    AMBIENT,        // 环境光纹理
    EMISSIVE,       // 自发光纹理
    HEIGHT,         // 高度图（常作为法线纹理）
    NORMALS,        // 法线纹理
    SHININESS,      // 光泽度纹理
    OPACITY,        // 透明度纹理
    DISPLACEMENT,   // 位移纹理
    LIGHTMAP,       // 光照贴图，镜面光贴图
    REFLECTION,     // 反射纹理
    //PBR材质
    BASE_COLOR,     //基础颜色纹理
    NORMAL_CAMERA,  //法线纹理，基于相机空间
    EMISSION_COLOR, //自发光颜色纹理
    METALNESS,      //金属度纹理
    DIFFUSE_ROUGHNESS,  //粗糙度纹理
    AMBIENT_OCCLUSION,  //环境光遮蔽纹理
    COUNT,              //材质纹理计数值
    CUBEMAP              //天空盒纹理
};


struct Texture {
    uint32_t id;
    TextureType type;
    std::string path;
    std::string name;   //对应shader中的名字

    int width, height, nrComponents;    // 像素通道数 number of components per pixel
    std::shared_ptr<unsigned char> data;
    virtual void* getData() {
        return data.get();
    }
    virtual void setData(std::shared_ptr<unsigned char> datat) {
        data = datat;
    }
    //unsigned char* data;
    //~Texture();
};
struct HDRTexture:public Texture {
    std::shared_ptr<float> data;
    void* getData() {
        return data.get();
    }
    void setData(std::shared_ptr<float> datat) {
        data = datat;
    }
};


class TextureManager {
private:
    uint32_t nextId;
    std::unordered_map<uint32_t, std::shared_ptr<Texture>> textureIdMap;	// 纹理Id映射
    std::unordered_map<std::string, uint32_t> texturePathMap;	// 纹理Path映射
public:
    TextureManager() { nextId = 0; }
    Texture* getTextureByPath(std::string path);
    Texture* getTextureById(uint32_t id);
    uint32_t registerTexture(std::shared_ptr<Texture> tmgr);
    uint32_t loadTexture(const std::string& path, aiTextureType type, std::string name,bool isFlip = false);
    uint32_t loadTexture(const std::string& path, TextureType type, std::string name,bool isFlip=false);
    uint32_t loadHDRTexture(const std::string& path, TextureType type, std::string name, bool isFlip = true);
    std::vector<uint32_t> loadMaterialTextures(aiMaterial* mat, std::string directory, aiTextureType type,std::string name);
    void removeTexture(uint32_t id);
};