#pragma once
//自己的着色器类
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <glad/glad.h>; // 包含glad来获取所有的必须OpenGL头文件

#include "Utils/StringUtils.h"

enum struct ShaderType :int {
    VertexShader,       //顶点着色器
    FragmentShader,     //片段着色器
    GeometryShader,     //几何着色器
    ComputeShader       //计算着色器
};
class Shader {
public:
    Shader() = default;
    //相对路径
    bool compileFromFile(ShaderType type, const std::string& path);      //从文件读取
    bool compileFromSource(ShaderType type, const std::string& path);    //从源码编译

    ShaderType type;
    uint32_t id;
    std::string name;
    std::string relativepath;   
};

class ShaderProgram
{
public:

    ShaderProgram();
    ~ShaderProgram();
    // 使用程序
    void attachShader(const Shader& shader);
    bool link();
    void use() const;

    // 设置变量
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec2(const std::string& name, const glm::vec2& value) const;
    void setVec2(const std::string& name, float x, float y) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setVec3(const std::string& name, float x, float y, float z) const;
    void setVec4(const std::string& name, const glm::vec4& value) const;
    void setVec4(const std::string& name, float x, float y, float z, float w) const;
    void setMat2(const std::string& name, const glm::mat2& mat) const;
    void setMat3(const std::string& name, const glm::mat3& mat) const;
    void setMat4(const std::string& name, const glm::mat4& mat) const;
    
    // 程序ID
    GLuint Program;
    std::string name;
    std::string path;
};
