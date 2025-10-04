#include "ShaderManager.h"

ShaderManager::ShaderManager() {
	//shaderPathMap = std::unordered_map<std::string, uint32_t>();
}

uint32_t ShaderManager::loadShaderFromFile(ShaderType type, const std::string& path) {
	std::string patht = normalizePath(path);
	auto it = shaderPathMap.find(patht);
	if (it != shaderPathMap.end()) {
		return shaderIdMap[it->second]->id;
	}
	std::shared_ptr<Shader> shader = std::make_shared<Shader>();

	//源码
	std::string sourceCode;
	//文件流
	std::ifstream ShaderFile;
	//保证ifstream对象可以抛出异常
	ShaderFile.exceptions(std::ifstream::badbit);
	try {
		//打开文件
		ShaderFile.open(patht);
		std::stringstream ShaderStream;
		// 读取文件的缓冲内容到流中
		ShaderStream << ShaderFile.rdbuf();
		// 关闭文件
		ShaderFile.close();
		// 转换流至string类型
		sourceCode = ShaderStream.str();
	}
	catch (std::ifstream::failure e)
	{
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
	}

	if (!shader->compile(type, sourceCode)) {
		return UINT32_MAX;
	}
	registerShader(shader);
	return shader->id;
}

uint32_t ShaderManager::loadShaderFromSource(ShaderType type, const std::string& source) {
	std::shared_ptr<Shader> shader = std::make_shared<Shader>();
	if (!shader->compile(type, source)) {
		return UINT32_MAX;
	}
	registerShader(shader);
	return shader->id;
}

Shader& ShaderManager::getShader(std::string& name) {
	auto it = shaderNameMap.find(name);
	if (it != shaderNameMap.end()) {
		return getShader(it->second);
	}
	return Shader();
}
Shader& ShaderManager::getShader(uint32_t id) {
	auto it = shaderIdMap.find(id);
	if (it != shaderIdMap.end()) {
		return *it->second;
	}
	return Shader();
}
bool ShaderManager::removeShader(uint32_t id) {
	auto it = shaderIdMap.find(id);
	if (it != shaderIdMap.end()) {
		glDeleteShader(id);
		shaderIdMap.erase(it);
		return true;
	}
	
	return false;
}
bool ShaderManager::removeShader(std::string& name) {
	auto it = shaderNameMap.find(name);
	if (it != shaderNameMap.end()) {
		removeShader(it->second);
		return true;
	}

	return false;
}

bool ShaderManager::registerShader(std::shared_ptr<Shader> shader) {
	shaderIdMap[shader->id] = shader;
	if (shaderNameMap.count(shader->name)) {
		LOG_WARN("{} already exist! 可能无法通过name准确索引shader",shader->name);
		//std::cout << "WARING," << shader->name << " already exist! 可能无法通过name准确索引shader" << std::endl;
	}
	shaderNameMap[shader->name] = shader->id;
	shaderPathMap[shader->relativePath] = shader->id;
	return true;
}

uint32_t ShaderManager::createShaderProgram(std::string name) {
	auto it = shaderProgramNameMap.find(name);
	if (name!=""&&it != shaderProgramNameMap.end()) {
		LOG_ERROR("ShaderManager::createShaderProgram error: ShaderProgram {} already exists!",name);
		return UINT32_MAX;
	}
	std::shared_ptr<ShaderProgram> sp = std::make_shared<ShaderProgram>();
	sp->name = name;
	sp->Program = glCreateProgram();
	shaderProgramIdMap[sp->Program] = sp;
	return sp->Program;
}

ShaderProgram* ShaderManager::getShaderProgram(std::string name) {
	auto it = shaderProgramNameMap.find(name);
	if (it != shaderProgramNameMap.end()) {
		return shaderProgramIdMap[it->second].get();
	}
	return nullptr;
}
ShaderProgram* ShaderManager::getShaderProgram(uint32_t id) {
	auto it = shaderProgramIdMap.find(id);
	if (it != shaderProgramIdMap.end()) {
		return it->second.get();
	}
	return nullptr;
}
void ShaderManager::removeShaderProgram(std::string name) {
	auto it = shaderProgramNameMap.find(name);
	if (it == shaderProgramNameMap.end()) {
		shaderProgramNameMap.erase(it);
	}
}
bool ShaderManager::registerShaderProgram(std::shared_ptr<ShaderProgram> shaderProgram) {
	shaderProgramIdMap[shaderProgram->Program] = shaderProgram;
	if (shaderNameMap.count(shaderProgram->name)) {
		std::cout << "WARING," << shaderProgram->name << " already exist! 可能无法通过name准确索引shader" << std::endl;
	}
	shaderNameMap[shaderProgram->name] = shaderProgram->Program;
	shaderPathMap[shaderProgram->relativePath] = shaderProgram->Program;
	return true;
}

ShaderManager::~ShaderManager() {

}


