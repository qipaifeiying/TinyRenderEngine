#pragma once

#include <set>
#include <unordered_map>\

#include "Shader.h"
#include <Utils/StringUtils.h>
#include "Logger/Logger.h"

// 管理缓存中的对象，编译链接shaderprogram后删除shader资源，不再单独管理shader
class ShaderProgramManager {
	std::unordered_map<uint32_t, std::shared_ptr<Shader>> shaderIdMap;
	std::unordered_map<std::string, uint32_t> shaderNameMap;
	std::unordered_map<std::string, uint32_t> shaderPathMap;				//path映射，防止重复加载

	std::unordered_map<uint32_t, std::shared_ptr<ShaderProgram>> shaderProgramIdMap;
	std::unordered_map<std::string, uint32_t> shaderProgramNameMap;		//名字索引shader
	std::unordered_map<std::string, uint32_t> shaderProgramPathMap;		//名字索引shader

public:
	ShaderProgramManager();

	//相对路径
	uint32_t loadShaderFromFile(ShaderType type, const std::string& path);      //从文件读取
	uint32_t loadShaderFromSource(ShaderType type, const std::string& path);    //从源码编译
	Shader& getShader(std::string& name);
	Shader& getShader(uint32_t id);
	bool removeShader(std::string& name);
	bool removeShader(uint32_t handle);
	bool registerShader(std::shared_ptr<Shader> shader);

	uint32_t createShaderProgram(std::string name = "");
	ShaderProgram* getShaderProgram(std::string name);
	ShaderProgram* getShaderProgram(uint32_t id);
	void removeShaderProgram(std::string name = "");
	bool registerShaderProgram(std::shared_ptr<ShaderProgram> shaderProgram);

	~ShaderProgramManager();

};
