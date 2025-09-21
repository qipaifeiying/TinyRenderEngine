#include "shader.h"

Shader::Shader() {}

Shader::Shader(std::string vertexPath, std::string fragmentPath)
{
	//源码
	std::string vertexCode;
	std::string fragmentCode;
	//文件流
	std::ifstream vShaderFile;
	std::ifstream fShaderFile;
	//保证ifstream对象可以抛出异常
	vShaderFile.exceptions(std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::badbit);
	try {
		//打开文件
		vShaderFile.open(vertexPath);
		fShaderFile.open(fragmentPath);
		std::stringstream vShaderStream, fShaderStream;
		// 读取文件的缓冲内容到流中
		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();
		// 关闭文件
		vShaderFile.close();
		fShaderFile.close();
		// 转换流至string类型
		vertexCode = vShaderStream.str();
		fragmentCode = fShaderStream.str();
	}
	catch (std::ifstream::failure e)
	{
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
	}
	//string类型转为GLchar*
	const GLchar* vShaderCode = vertexCode.c_str();
	const GLchar* fShaderCode = fragmentCode.c_str();

	//创建着色器对象
	GLuint vertexShader, fragmentShader;
	GLint success;
	GLchar infoLog[512];
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	//编译着色器
	glShaderSource(vertexShader, 1, &vShaderCode, NULL);
	glCompileShader(vertexShader);
	//处理错误信息
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << vertexPath << " ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fShaderCode, NULL);
	glCompileShader(fragmentShader);
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		std::cout << fragmentPath << " ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	//创建着色器程序对象
	Program = glCreateProgram();
	//添加着色器
	glAttachShader(Program, vertexShader);
	glAttachShader(Program, fragmentShader);
	glLinkProgram(Program);
	//处理错误信息
	glGetProgramiv(Program, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(Program, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::PROGRAM::LINK_FAILED\n" << infoLog << std::endl;
	}

	//链接程序后即可删除着色器对象
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}
void Shader::Use() {
	glUseProgram(Program);
}

void Shader::setBool(const std::string& name, bool value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform1i(loc, (int)value);
}
// ------------------------------------------------------------------------
void Shader::setInt(const std::string& name, int value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform1i(loc, value);
}
// ------------------------------------------------------------------------
void Shader::setFloat(const std::string& name, float value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform1f(loc, value);
}
// ------------------------------------------------------------------------
void Shader::setVec2(const std::string& name, const glm::vec2& value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform2fv(loc, 1, &value[0]);
}
void Shader::setVec2(const std::string& name, float x, float y) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform2f(loc, x, y);
}
// ------------------------------------------------------------------------
void Shader::setVec3(const std::string& name, const glm::vec3& value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform3fv(loc, 1, &value[0]);
}
void Shader::setVec3(const std::string& name, float x, float y, float z) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform3f(loc, x, y, z);
}
// ------------------------------------------------------------------------
void Shader::setVec4(const std::string& name, const glm::vec4& value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform4fv(loc, 1, &value[0]);
}
void Shader::setVec4(const std::string& name, float x, float y, float z, float w) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform4f(loc, x, y, z, w);
}
// ------------------------------------------------------------------------
void Shader::setMat2(const std::string& name, const glm::mat2& mat) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniformMatrix2fv(loc, 1, GL_FALSE, &mat[0][0]);
}
// ------------------------------------------------------------------------
void Shader::setMat3(const std::string& name, const glm::mat3& mat) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniformMatrix3fv(loc, 1, GL_FALSE, &mat[0][0]);
}
// ------------------------------------------------------------------------
void Shader::setMat4(const std::string& name, const glm::mat4& mat) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniformMatrix4fv(loc, 1, GL_FALSE, &mat[0][0]);
}