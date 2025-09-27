#include "Shader.h"

bool Shader::compileFromFile(ShaderType type, const std::string& patht) {
	relativepath = normalizePath(patht);
	std::string abpath = getAbsolutePath(patht);
	//源码
	std::string source;
	//文件流
	std::ifstream ShaderFile;
	//保证ifstream对象可以抛出异常
	ShaderFile.exceptions(std::ifstream::badbit);
	try {
		//打开文件
		ShaderFile.open(abpath);

		std::stringstream ShaderStream;
		// 读取文件的缓冲内容到流中
		ShaderStream << ShaderFile.rdbuf();
		// 关闭文件
		ShaderFile.close();
		// 转换流至string类型
		source = ShaderStream.str();
	}
	catch (std::ifstream::failure e)
	{
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
	}
	compileFromSource(type, source);
	name = getFilenameWithoutExtension(abpath);
	return true;
}

bool Shader::compileFromSource(ShaderType type, const std::string& source) {

	GLenum shaderType;
	switch (type) {
		case ShaderType::VertexShader:
			shaderType = GL_VERTEX_SHADER;
			break;
		case ShaderType::FragmentShader:
			shaderType = GL_FRAGMENT_SHADER;
			break;
		case ShaderType::GeometryShader:
			shaderType = GL_GEOMETRY_SHADER;
			break;
		case ShaderType::ComputeShader:
			shaderType = GL_COMPUTE_SHADER;
			break;
		default:
			std::cout << "ShaderType is error!" << std::endl;
			return false;
	}

	GLuint shader = glCreateShader(shaderType);
	const char* src = source.c_str();
	glShaderSource(shader, 1, &src, nullptr);

	glCompileShader(shader);

	// 检查错误
	GLint success;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		GLint logLength;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

		std::string log(logLength, ' ');
		glGetShaderInfoLog(shader, logLength, nullptr, &log[0]);
		std::cerr << "Shader compilation failed ("
			<< shaderType << "):\n" << log << std::endl;

		glDeleteShader(shader);
		return false;
	}

	return true;
}

ShaderProgram::ShaderProgram() {
	//创建着色器程序对象
	Program = glCreateProgram();
}
ShaderProgram::~ShaderProgram() {
	glDeleteProgram(Program);
}
void ShaderProgram::attachShader(const Shader& shader) {
	
	//添加着色器
	glAttachShader(Program, shader.id);
}
bool ShaderProgram::link() {
	GLint success;
	glLinkProgram(Program);
	//处理错误信息
	glGetProgramiv(Program, GL_LINK_STATUS, &success);
	if (!success) {
		GLint logLength;
		std::string log(logLength, ' ');

		glGetProgramInfoLog(Program, GL_INFO_LOG_LENGTH, NULL, &log[0]);
		std::cout << "ERROR::SHADER::PROGRAM::LINK_FAILED\n" << log << std::endl;
		return false;
	}
	//删除shader不在这里实现，shader的生命周期由shaderManager实现
	return true;
}
void ShaderProgram::use() const {
	glUseProgram(Program);
}

void ShaderProgram::setBool(const std::string& name, bool value) const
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
void ShaderProgram::setInt(const std::string& name, int value) const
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
void ShaderProgram::setFloat(const std::string& name, float value) const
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
void ShaderProgram::setVec2(const std::string& name, const glm::vec2& value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform2fv(loc, 1, &value[0]);
}
void ShaderProgram::setVec2(const std::string& name, float x, float y) const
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
void ShaderProgram::setVec3(const std::string& name, const glm::vec3& value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform3fv(loc, 1, &value[0]);
}
void ShaderProgram::setVec3(const std::string& name, float x, float y, float z) const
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
void ShaderProgram::setVec4(const std::string& name, const glm::vec4& value) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniform4fv(loc, 1, &value[0]);
}
void ShaderProgram::setVec4(const std::string& name, float x, float y, float z, float w) const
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
void ShaderProgram::setMat2(const std::string& name, const glm::mat2& mat) const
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
void ShaderProgram::setMat3(const std::string& name, const glm::mat3& mat) const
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
void ShaderProgram::setMat4(const std::string& name, const glm::mat4& mat) const
{
	int loc = glGetUniformLocation(Program, name.c_str());
	if (loc == -1)
	{
		std::cout << name << " is not found" << std::endl;
		exit(1);
	}
	glUniformMatrix4fv(loc, 1, GL_FALSE, &mat[0][0]);
}