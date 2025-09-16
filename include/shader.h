#pragma once
//自己的着色器类
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glad/glad.h>;// 包含glew来获取所有的必须OpenGL头文件

class Shader
{
public:
    // 程序ID
    GLuint Program;
    // 构造器读取并构建着色器
    Shader();
    Shader(std::string vertexPath, std::string fragmentPath);
    // 使用程序
    void Use();
};