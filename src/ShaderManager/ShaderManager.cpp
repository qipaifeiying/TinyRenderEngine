#include "ShaderManager.h"


uint32_t ShaderManager::loadShaderFromFile(ShaderType type, const std::string& path) {
	std::string patht = normalizePath(path);

	auto it = shaderPathMap.find(patht);
	if (it != shaderPathMap.end()) {
		return shaderIdMap[it->second]->id;
	}
	std::shared_ptr<Shader> shader=std::make_shared<Shader>();
	shader->compile(type, path);
	registerShader(shader);
	return shader->id;
}

uint32_t ShaderManager::loadShaderFromSource(ShaderType type, const std::string& source) {
	std::shared_ptr<Shader> shader = std::make_shared<Shader>();
	shader->compile(type, source);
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
		std::cout << "WARING," << shader->name << " already exist! 可能无法通过name准确索引shader" << std::endl;
	}
	shaderNameMap[shader->name] = shader->id;
	shaderPathMap[shader->relativePath] = shader->id;
	return true;
}

std::shared_ptr<ShaderProgram> ShaderManager::createShaderProgram(std::string name) {
	auto it = shaderProgramNameMap.find(name);
	if (it == shaderProgramNameMap.end()) {
		std::cout << "ShaderManager::createShaderProgram error: ShaderProgram " << name << " already exists!" << std::endl;
		return nullptr;
	}
	std::shared_ptr<ShaderProgram> sp = std::make_shared<ShaderProgram>();
	sp->name = name;
	shaderProgramIdMap[sp->Program] = sp;
	return sp;
}

ShaderProgram& ShaderManager::getShaderProgram(std::string name) {
	auto it = shaderProgramNameMap.find(name);
	if (it != shaderProgramNameMap.end()) {
		return *shaderProgramIdMap[it->second];
	}
	return ShaderProgram();
}
ShaderProgram& ShaderManager::getShaderProgram(uint32_t id) {
	auto it = shaderProgramIdMap.find(id);
	if (it != shaderProgramIdMap.end()) {
		return *it->second;
	}
	return ShaderProgram();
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


