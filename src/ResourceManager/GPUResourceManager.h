#pragma once
/* GPU资源管理器，负责CPU相关数据上传到CPU
*/
#include <vector>
#include <memory>
#include <unordered_map>
#include <glad/glad.h>      // 包含glad来获取OpenGL头文件
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "ShaderManager/ShaderManager.h"
#include "TextureManager.h"
#include "ModelManager.h"
#include "Logger/Logger.h"
#include "Utils/Debug.h"
#include "Cubemap.h"

class MeshGL {
public:
	uint32_t id;
	GLuint vao;
	GLuint vbo;
	GLuint ebo;
	GLuint indexCount,vertexCount;
	void destroy();
	MeshGL() : vao(0), vbo(0), ebo(0), id(0), indexCount(0), vertexCount(0) {}
	~MeshGL() {
		destroy();
	}
};

class TextureGL {
public:
	uint32_t textureId;
	uint32_t textureGLId;
};

//struct CubemapGL {
//	uint32_t cubemapId;
//	uint32_t textureId;
//};

//class LightGL {
//
//};
//主要是GPU数据的管理，不包括shader
class GPUResourceManager {
	//std::shared_ptr<ModelManager> modelManager; // CPU资源管理器的引用
	std::unordered_map<uint32_t, std::shared_ptr<MeshGL>> meshGLIdMap; // 使用meshID映射meshGL

	//注意
	std::unordered_map<uint32_t, std::shared_ptr<TextureGL>> textureGLIdMap; // 使用textureId映射textureGL
	std::unordered_map<std::string, uint32_t> textureGLPathMap; // 使用texturePath映射meshGL,防止同一张纹理被以不同类型上传到GPU
	//std::unordered_map<uint32_t, std::shared_ptr<LightGL>> lightGLMap; // 使用lightID映射lightGL

	std::shared_ptr<ShaderManager> shaderManager;


	//目前假设只有一个立方体贴图
	//std::shared_ptr<CubemapGL> cubemapGL;
	uint32_t cubemapId;		//立方体贴图
	uint32_t irradianceId;	//对应的辐照度贴图
	uint32_t prefilterEnvMapId;	//预滤波环境贴图
	uint32_t BRDFIntegrationMapId;	//BRDF积分贴图

	//usage GL_DYNAMIC_DRAW, GL_STATIC_DRAW, GL_STREAM_DRAW
	GLuint createVBO(const Mesh& mesh, GLenum usage = GL_STATIC_DRAW);
	GLuint createEBO(const Mesh& mesh, GLenum usage = GL_STATIC_DRAW);
	void setVertexAttrib(const Mesh& mesh);
	void setVertexAttribFull();

	GLuint createTexture();
	void configTexture();

public:
	GPUResourceManager();
	~GPUResourceManager() = default;

	std::shared_ptr<MeshGL> setupMesh(Mesh* mesh, GLenum usage = GL_STATIC_DRAW, bool isfull = false);
	GLuint uploadMesh(Mesh* mesh, GLenum usage = GL_STATIC_DRAW, bool isfull = false);

	GLuint uploadTexture(Texture* texture);

	TextureGL* getTextureGL(uint32_t id);

	//bool uploadLight(std::shared_ptr<Light> light);
	const MeshGL& getMeshGL(uint32_t id);
	bool removeMeshGL(uint32_t id);

	uint32_t uploadCubemap(std::vector<Texture*>);
	uint32_t getCubemapGL();

	//shader Manager
	const ShaderManager& getShaderManager();
	const Shader& getShader(uint32_t id);
	uint32_t loadShaderFromFile(ShaderType type, std::string path);
	uint32_t createShaderProgram(std::string name);
	ShaderProgram* getShaderProgram(uint32_t id);

	//等距柱状投影转立方体贴图
	uint32_t equirectangularMapToCubemap(Texture*);
	/*立方体贴图的卷积，生成辐照度贴图
	参数  立方体贴图id
	*/
	uint32_t cubemapToIrradiance(uint32_t cubemapId=UINT32_MAX);

	//计算预滤波环境贴图
	uint32_t createPrefilterEnvMap();

	//计算BRDF积分贴图
	uint32_t createBRDFIntegrationMap();

};