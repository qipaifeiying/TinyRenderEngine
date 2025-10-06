#include "GPUResourceManager.h"

// 暂时实现为局部函数
unsigned int quadVAO = 0;
unsigned int quadVBO;
void renderQuad()
{
    if (quadVAO == 0)
    {
        float quadVertices[] = {
            // positions        // texture Coords
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        };
        // setup plane VAO
        glGenVertexArrays(1, &quadVAO);
        glGenBuffers(1, &quadVBO);
        glBindVertexArray(quadVAO);
        glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    }
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

GPUResourceManager::GPUResourceManager() {
    shaderManager = std::make_shared<ShaderManager>();
    //modelManager = std::make_shared<ModelManager>();
    cubemapId = UINT32_MAX;
    irradianceId = UINT32_MAX;
}

void MeshGL::destroy() {
    if (vbo != 0) {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }
    if (ebo != 0) {
		glDeleteBuffers(1, &ebo);
		ebo = 0;
    }
    if (vao != 0) {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
	}
    LOG_DEBUG("MeshGL destroy!");
}

void GPUResourceManager::setVertexAttribFull() {
    // 绑定顶点属性
    GLuint attribIndex = 0;
    // 位置
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    attribIndex++;

    //法线
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    attribIndex++;

    //颜色
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    attribIndex++;

    //纹理
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    attribIndex++;
    //切线
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
    attribIndex++;
    //副切线
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, biTangent));
    attribIndex++;

}

void GPUResourceManager::setVertexAttrib(const Mesh& mesh) {
    // 绑定顶点属性
    GLuint attribIndex = 0;
    // 位置
    glEnableVertexAttribArray(attribIndex);
    glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    attribIndex++;

    if (mesh.hasNormal) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    }
    else {
        glDisableVertexAttribArray(attribIndex);
    }
    attribIndex++;

    if (mesh.hasColor) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    }
    else {
        glDisableVertexAttribArray(attribIndex);

    }
    attribIndex++;

    if (mesh.hasTexCoord) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    }
    else {
        glDisableVertexAttribArray(attribIndex);
    }
    attribIndex++;

    if (mesh.hasTangent) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
    }
    else {
        glDisableVertexAttribArray(attribIndex);
    }
    attribIndex++;

    if (mesh.hasBiTangent) {
        glEnableVertexAttribArray(attribIndex);
        glVertexAttribPointer(attribIndex, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, biTangent));
    }
    else {
        glDisableVertexAttribArray(attribIndex);
    }
    attribIndex++;

}

GLuint GPUResourceManager::createVBO(const Mesh& mesh, GLenum usage) {
    // OpenGL 缓冲
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(Vertex), mesh.vertices.data(), usage);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    return vbo;
}

GLuint GPUResourceManager::createEBO(const Mesh& mesh, GLenum usage) {
    GLuint ebo;
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices.size() * sizeof(uint32_t), mesh.indices.data(), usage);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); // 解绑
    return ebo;
}
std::shared_ptr<MeshGL> GPUResourceManager::setupMesh(Mesh* mesh, GLenum usage, bool isfull) {

    std::shared_ptr<MeshGL> meshGL = std::make_shared<MeshGL>();

    GLuint vao, vbo, ebo;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    vbo = createVBO(*mesh, usage);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    ebo = createEBO(*mesh, usage);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);

    // 根据网格属性设置顶点属性指针
    if (isfull) {
        setVertexAttribFull();
    }
    else {
        setVertexAttrib(*mesh);
    }

    glBindVertexArray(0); // 解绑VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);   // 解绑vbo
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    meshGL->vao = vao;
    meshGL->vbo = vbo;
    meshGL->ebo = ebo;
    return meshGL;
}

GLuint GPUResourceManager::uploadMesh(Mesh* mesh, GLenum usage, bool isfull) {

    if (!mesh) {
        LOG_ERROR("Mesh not found in CPUResourceManager");
        //std::cerr << "Mesh not found in CPUResourceManager: ID " << mesh->id << std::endl;
        return UINT32_MAX;
    }

    std::shared_ptr<MeshGL> meshGL = setupMesh(mesh, usage, isfull);
    meshGLIdMap[mesh->id] = meshGL;

    meshGL->indexCount = mesh->getIndexCount();
    meshGL->vertexCount = mesh->getVertexCount();
    meshGL->id = mesh->id;

    return mesh->id;
}

const MeshGL& GPUResourceManager::getMeshGL(uint32_t id) {
	auto it = meshGLIdMap.find(id);
    if(it!=meshGLIdMap.end())
	return *it->second;

    return MeshGL();
}

bool GPUResourceManager::removeMeshGL(uint32_t id) {
	auto it = meshGLIdMap.find(id);
	if (it != meshGLIdMap.end()) {
		it->second->destroy();
        meshGLIdMap.erase(it);
		return true;
	}
	return false;
}



TextureGL* GPUResourceManager::getTextureGL(uint32_t id) {
    auto it = textureGLIdMap.find(id);
    if (it != textureGLIdMap.end())
        return it->second.get();

    return nullptr;
}

GLuint GPUResourceManager::createTexture() {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    return textureID;
}

void GPUResourceManager::configTexture() {
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}
uint32_t GPUResourceManager::uploadTexture(Texture* texture)
{
    if (textureGLIdMap.find(texture->id) != textureGLIdMap.end()) {
        return texture->id;
    }
    if (textureGLPathMap.find(texture->path) != textureGLPathMap.end()) {
        auto textureGL = textureGLIdMap[textureGLPathMap[texture->path]];
        textureGLIdMap[texture->id] = textureGL;
        return texture->id;
    }
    std::shared_ptr<TextureGL> textureGL = std::make_shared<TextureGL>();

    textureGLIdMap[texture->id] = textureGL;
    textureGLPathMap[texture->path] = texture->id;
    
    unsigned int textureID = createTexture();
    
    GLenum format;
    if (texture->nrComponents == 1)
        format = GL_RED;
    else if (texture->nrComponents == 3)
        format = GL_RGB;
    else if (texture->nrComponents == 4)
        format = GL_RGBA;

    glBindTexture(GL_TEXTURE_2D, textureID);

    configTexture();

    //上传数据
    glTexImage2D(GL_TEXTURE_2D, 0, format, texture->width, texture->height, 0, format, GL_UNSIGNED_BYTE, texture->data.get());
    glGenerateMipmap(GL_TEXTURE_2D);

    //stbi_image_free(texture->data);

    textureGL->textureId = texture->id;
    textureGL->textureGLId = textureID;
    //textureGL->name = texture->name;
    //textureGL->type = texture->type;

    return textureID;
}
uint32_t GPUResourceManager::uploadCubemap(std::vector<Texture*> textures) {
    uint32_t textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    GLenum format;
    if (textures[0]->nrComponents == 1)
        format = GL_RED;
    else if (textures[0]->nrComponents == 3)
        format = GL_RGB;
    else if (textures[0]->nrComponents == 4)
        format = GL_RGBA;

    for (int i = 0; i < textures.size(); i++) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
            0, format, textures[i]->width, textures[i]->height, 0, format, GL_UNSIGNED_BYTE, 
            static_cast<unsigned char*>(textures[i]->getData()));
    }
    
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    cubemapId = textureID;

    return textureID;
}
uint32_t GPUResourceManager::getCubemapGL() {
    return cubemapId;
}

const ShaderManager& GPUResourceManager::getShaderManager() {
    return *shaderManager;
}

const Shader& GPUResourceManager::getShader(uint32_t id) {
    return shaderManager->getShader(id);
}

uint32_t GPUResourceManager::loadShaderFromFile(ShaderType type, std::string path) {
    LOG_INFO("加载Shader: {}", path);
    if (!fs::exists(fs::path(path))) {
        LOG_ERROR("Shader文件:{} 不存在！", path);
        return UINT32_MAX;
    }
    return shaderManager->loadShaderFromFile(type, path);
}

uint32_t GPUResourceManager::createShaderProgram(std::string name) {
    return shaderManager->createShaderProgram(name);
}

ShaderProgram* GPUResourceManager::getShaderProgram(uint32_t id) {
    auto it = shaderManager->getShaderProgram(id);
    return it;
}

uint32_t GPUResourceManager::equirectangularMapToCubemap(Texture* equirectangularMap) {
    unsigned int hdrTexture;
    float* data = static_cast<float*>(equirectangularMap->getData());
    if (data)
    {
        glGenTextures(1, &hdrTexture);
        glBindTexture(GL_TEXTURE_2D, hdrTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, equirectangularMap->width, equirectangularMap->height, 0, GL_RGB, GL_FLOAT, data);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        //stbi_image_free(data);
    }
    else
    {
        LOG_ERROR("Failed to load HDR image.");

        //std::cout << "Failed to load HDR image." << std::endl;
    }

    // pbr: setup framebuffer
    // ----------------------
    unsigned int captureFBO;
    unsigned int captureRBO;
    glGenFramebuffers(1, &captureFBO);
    glGenRenderbuffers(1, &captureRBO);

    //分辨率设置为原纹理的高度，一般hdr纹理的宽高比为2
    int resolution = equirectangularMap->height;

    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, resolution, resolution);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, captureRBO);

    // pbr: setup cubemap to render to and attach to framebuffer
    // ---------------------------------------------------------
    unsigned int envCubemap;
    glGenTextures(1, &envCubemap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, envCubemap);
    for (unsigned int i = 0; i < 6; ++i)
    {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F, resolution, resolution, 0, GL_RGB, GL_FLOAT, nullptr);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // 设置投影矩阵和六个方向的观察矩阵
    // ----------------------------------------------------------------------------------------------
    glm::mat4 captureProjection = glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f);
    glm::mat4 captureViews[] =
    {
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  1.0f,  0.0f), glm::vec3(0.0f,  0.0f,  1.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f,  0.0f), glm::vec3(0.0f,  0.0f, -1.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  0.0f,  1.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  0.0f, -1.0f), glm::vec3(0.0f, -1.0f,  0.0f))
    };

    //加载skybox shader
    std::string path = std::string(PROJECT_ROOT_DIR) + "/shaders/cubemap.vs";
    uint32_t s1 = loadShaderFromFile(ShaderType::VertexShader, path);
    if (s1 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    path = std::string(PROJECT_ROOT_DIR) + "/shaders/equirectangularToCubemap.fs";
    uint32_t s2 = loadShaderFromFile(ShaderType::FragmentShader, path);
    if (s2 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    LOG_INFO("链接skyBoxShaderProgram");
    uint32_t spid = createShaderProgram("equirectangularToCubemap");
    ShaderProgram* equirectangularToCubemapSP = getShaderProgram(spid);

    equirectangularToCubemapSP->attachShader(getShader(s1));
    equirectangularToCubemapSP->attachShader(getShader(s2));

    glDeleteShader(s1);
    glDeleteShader(s2);

    if (!equirectangularToCubemapSP->link()) {
        LOG_ERROR("ShaderProgram {} 链接失败", equirectangularToCubemapSP->name);
        exit(1);
    }

    // 将HDR等距柱状投影环境贴图转为立方体贴图
    // ----------------------------------------------------------------------

    equirectangularToCubemapSP->use();
    equirectangularToCubemapSP->setInt("equirectangularMap", 0);
    equirectangularToCubemapSP->setMat4("projection", captureProjection);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, hdrTexture);

    glViewport(0, 0, resolution, resolution); // 配置大小为要捕获的贴图大小
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);

    Mesh* mesh = new SkyBoxCubeMesh();
    std::shared_ptr<MeshGL> meshGL = setupMesh(mesh);

    for (unsigned int i = 0; i < 6; ++i)
    {
        equirectangularToCubemapSP->setMat4("view", captureViews[i]);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, envCubemap, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // render Cube
        glBindVertexArray(meshGL->vao);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);
        glBindVertexArray(0);
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glDeleteFramebuffers(1, &captureFBO);   // 删除FBO
    glDeleteRenderbuffers(1, &captureRBO);  // 删除RBO
    cubemapId = envCubemap;

    return envCubemap;
}
uint32_t GPUResourceManager::cubemapToIrradiance(uint32_t cubemapIdt) {
    if (cubemapIdt == UINT32_MAX) {
        cubemapIdt = cubemapId;
    }

    // 设置投影矩阵和六个方向的观察矩阵
    // ----------------------------------------------------------------------------------------------
    glm::mat4 captureProjection = glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f);
    glm::mat4 captureViews[] =
    {
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  1.0f,  0.0f), glm::vec3(0.0f,  0.0f,  1.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f,  0.0f), glm::vec3(0.0f,  0.0f, -1.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  0.0f,  1.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  0.0f, -1.0f), glm::vec3(0.0f, -1.0f,  0.0f))
    };

    //加载irradianceConvolution shader
    std::string path = std::string(PROJECT_ROOT_DIR) + "/shaders/cubemap.vs";
    uint32_t s1 = loadShaderFromFile(ShaderType::VertexShader, path);
    if (s1 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    path = std::string(PROJECT_ROOT_DIR) + "/shaders/irradianceConvolution.fs";
    uint32_t s2 = loadShaderFromFile(ShaderType::FragmentShader, path);
    if (s2 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    LOG_INFO("链接irrShaderProgram");
    uint32_t spid = createShaderProgram("irradianceConvolution");
    ShaderProgram* irradianceConvolutionShader = getShaderProgram(spid);

    irradianceConvolutionShader->attachShader(getShader(s1));
    irradianceConvolutionShader->attachShader(getShader(s2));

    glDeleteShader(s1);
    glDeleteShader(s2);

    if (!irradianceConvolutionShader->link()) {
        LOG_ERROR("ShaderProgram {} 链接失败", irradianceConvolutionShader->name);
        exit(1);
    }

    // 设置FBO
    unsigned int captureFBO;
    unsigned int captureRBO;
    glGenFramebuffers(1, &captureFBO);
    glGenRenderbuffers(1, &captureRBO);

    //卷积后的分辨率为32*32

    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, 32, 32);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, captureRBO);

    // pbr: create an irradiance cubemap, and re-scale capture FBO to irradiance scale.
    // --------------------------------------------------------------------------------
    unsigned int irradianceMap;
    glGenTextures(1, &irradianceMap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, irradianceMap);
    for (unsigned int i = 0; i < 6; ++i)
    {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F, 32, 32, 0, GL_RGB, GL_FLOAT, nullptr);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, 32, 32);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, captureRBO);


    // pbr: solve diffuse integral by convolution to create an irradiance (cube)map.
    // -----------------------------------------------------------------------------
    irradianceConvolutionShader->use();
    irradianceConvolutionShader->setInt("environmentMap", cubemapIdt);
    irradianceConvolutionShader->setMat4("projection", captureProjection);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapIdt);

    Mesh* mesh = new SkyBoxCubeMesh();
    std::shared_ptr<MeshGL> meshGL = setupMesh(mesh);

    glViewport(0, 0, 32, 32);   // 配置viewport大小和要生成的纹理大小相同
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    for (unsigned int i = 0; i < 6; ++i)
    {
        irradianceConvolutionShader->setMat4("view", captureViews[i]);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, irradianceMap, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // render Cube
        glBindVertexArray(meshGL->vao);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);
        glBindVertexArray(0);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glDeleteFramebuffers(1, &captureFBO);   // 删除FBO
    glDeleteRenderbuffers(1, &captureRBO);  // 删除RBO

    irradianceId = irradianceMap;

    return irradianceMap;
}

uint32_t GPUResourceManager::createPrefilterEnvMap() {
    // 设置投影矩阵和六个方向的观察矩阵
// ----------------------------------------------------------------------------------------------
    glm::mat4 captureProjection = glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f);
    glm::mat4 captureViews[] =
    {
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  1.0f,  0.0f), glm::vec3(0.0f,  0.0f,  1.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f,  0.0f), glm::vec3(0.0f,  0.0f, -1.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  0.0f,  1.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  0.0f, -1.0f), glm::vec3(0.0f, -1.0f,  0.0f))
    };

    //加载irradianceConvolution shader
    std::string path = std::string(PROJECT_ROOT_DIR) + "/shaders/cubemap.vs";
    uint32_t s1 = loadShaderFromFile(ShaderType::VertexShader, path);
    if (s1 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    path = std::string(PROJECT_ROOT_DIR) + "/shaders/prefilterEnvMap.fs";
    uint32_t s2 = loadShaderFromFile(ShaderType::FragmentShader, path);
    if (s2 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    LOG_INFO("链接irrShaderProgram");
    uint32_t spid = createShaderProgram("prefilterEnvMap");
    ShaderProgram* prefilterShader = getShaderProgram(spid);

    prefilterShader->attachShader(getShader(s1));
    prefilterShader->attachShader(getShader(s2));
    //Shader prefilterShader("2.2.2.cubemap.vs", "2.2.2.prefilter.fs");

    glDeleteShader(s1);
    glDeleteShader(s2);

    if (!prefilterShader->link()) {
        LOG_ERROR("ShaderProgram {} 链接失败", prefilterShader->name);
        exit(1);
    }

    // 设置FBO
    unsigned int captureFBO;
    unsigned int captureRBO;
    glGenFramebuffers(1, &captureFBO);
    glGenRenderbuffers(1, &captureRBO);
    // then re-configure capture framebuffer object and render screen-space quad with BRDF shader.
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);


    // pbr: create a pre-filter cubemap, and re-scale capture FBO to pre-filter scale.
    // --------------------------------------------------------------------------------
    unsigned int prefilterMap;
    glGenTextures(1, &prefilterMap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, prefilterMap);
    for (unsigned int i = 0; i < 6; ++i)
    {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB16F, 128, 128, 0, GL_RGB, GL_FLOAT, nullptr);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // be sure to set minification filter to mip_linear 
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // generate mipmaps for the cubemap so OpenGL automatically allocates the required memory.
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
    // pbr: run a quasi monte-carlo simulation on the environment lighting to create a prefilter (cube)map.
    // ----------------------------------------------------------------------------------------------------
    prefilterShader->use();
    prefilterShader->setInt("environmentMap", 0);
    prefilterShader->setMat4("projection", captureProjection);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapId);

    Mesh* mesh = new SkyBoxCubeMesh();
    std::shared_ptr<MeshGL> meshGL = setupMesh(mesh);

    unsigned int maxMipLevels = 5;
    for (unsigned int mip = 0; mip < maxMipLevels; ++mip)
    {
        // reisze framebuffer according to mip-level size.
        unsigned int mipWidth = static_cast<unsigned int>(128 * std::pow(0.5, mip));
        unsigned int mipHeight = static_cast<unsigned int>(128 * std::pow(0.5, mip));
        glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, mipWidth, mipHeight);
        glViewport(0, 0, mipWidth, mipHeight);

        float roughness = (float)mip / (float)(maxMipLevels - 1);
        prefilterShader->setFloat("roughness", roughness);
        for (unsigned int i = 0; i < 6; ++i)
        {
            prefilterShader->setMat4("view", captureViews[i]);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, prefilterMap, mip);

            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // render Cube
            glBindVertexArray(meshGL->vao);
            glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);
            glBindVertexArray(0);
        }
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glDeleteFramebuffers(1, &captureFBO);   // 删除FBO
    glDeleteRenderbuffers(1, &captureRBO);  // 删除RBO

    prefilterEnvMapId = prefilterMap;

    return prefilterMap;

}
uint32_t GPUResourceManager::createBRDFIntegrationMap() {


    //加载irradianceConvolution shader
    std::string path = std::string(PROJECT_ROOT_DIR) + "/shaders/brdf.vs";
    uint32_t s1 = loadShaderFromFile(ShaderType::VertexShader, path);
    if (s1 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    path = std::string(PROJECT_ROOT_DIR) + "/shaders/brdf.fs";
    uint32_t s2 = loadShaderFromFile(ShaderType::FragmentShader, path);
    if (s2 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    LOG_INFO("链接irrShaderProgram");
    uint32_t spid = createShaderProgram("BRDFIntegrationMap");
    ShaderProgram* brdfShader = getShaderProgram(spid);

    brdfShader->attachShader(getShader(s1));
    brdfShader->attachShader(getShader(s2));

    glDeleteShader(s1);
    glDeleteShader(s2);

    if (!brdfShader->link()) {
        LOG_ERROR("ShaderProgram {} 链接失败", brdfShader->name);
        exit(1);
    }

    // pbr: generate a 2D LUT from the BRDF equations used.
    // ----------------------------------------------------
    unsigned int brdfLUTTexture;
    glGenTextures(1, &brdfLUTTexture);

    // pre-allocate enough memory for the LUT texture.
    glBindTexture(GL_TEXTURE_2D, brdfLUTTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RG16F, 512, 512, 0, GL_RG, GL_FLOAT, 0);
    // be sure to set wrapping mode to GL_CLAMP_TO_EDGE
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // 设置FBO
    unsigned int captureFBO;
    unsigned int captureRBO;
    glGenFramebuffers(1, &captureFBO);
    glGenRenderbuffers(1, &captureRBO);

    // then re-configure capture framebuffer object and render screen-space quad with BRDF shader.
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, 512, 512);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, brdfLUTTexture, 0);

    glViewport(0, 0, 512, 512);
    brdfShader->use();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    renderQuad();

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glDeleteFramebuffers(1, &captureFBO);   // 删除FBO
    glDeleteRenderbuffers(1, &captureRBO);  // 删除RBO

    BRDFIntegrationMapId = brdfLUTTexture;

    return BRDFIntegrationMapId;
}
