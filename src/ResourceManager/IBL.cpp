#include "IBL.h"
#include "ResourceManager/ResourceManager.h"

IBLGenerator::IBLGenerator() {
    cubemapId = UINT32_MAX;
    // 设置投影矩阵和六个方向的观察矩阵
    // ----------------------------------------------------------------------------------------------
    captureProjection = glm::perspective(glm::radians(90.0f), 1.0f, 0.1f, 10.0f);
    captureViews =
    {
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  1.0f,  0.0f), glm::vec3(0.0f,  0.0f,  1.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f,  0.0f), glm::vec3(0.0f,  0.0f, -1.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  0.0f,  1.0f), glm::vec3(0.0f, -1.0f,  0.0f)),
        glm::lookAt(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f,  0.0f, -1.0f), glm::vec3(0.0f, -1.0f,  0.0f))
    };
    glGenFramebuffers(1, &captureFBO);
    glGenRenderbuffers(1, &captureRBO);
}

void IBLGenerator::Init(ShaderProgramManager* spmgr) {
    //加载irradianceConvolution shader
    std::string path = std::string(PROJECT_ROOT_DIR) + "/shaders/cubemap.vs";
    uint32_t s1 = spmgr->loadShaderFromFile(ShaderType::VertexShader, path);
    if (s1 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    path = std::string(PROJECT_ROOT_DIR) + "/shaders/irradianceConvolution.fs";
    uint32_t s2 = spmgr->loadShaderFromFile(ShaderType::FragmentShader, path);
    if (s2 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    LOG_INFO("链接irrShaderProgram");
    uint32_t spid = spmgr->createShaderProgram("irradianceConvolution");
    irradianceConvolutionShader = spmgr->getShaderProgram(spid);

    irradianceConvolutionShader->attachShader(spmgr->getShader(s1));
    irradianceConvolutionShader->attachShader(spmgr->getShader(s2));


    if (!irradianceConvolutionShader->link()) {
        LOG_ERROR("ShaderProgram {} 链接失败", irradianceConvolutionShader->name);
        exit(1);
    }

    glDeleteShader(s1);
    glDeleteShader(s2);
    //---------------------------加载irradianceConvolution shader-----------------------
    path = std::string(PROJECT_ROOT_DIR) + "/shaders/cubemap.vs";
    s1 = spmgr->loadShaderFromFile(ShaderType::VertexShader, path);
    if (s1 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    path = std::string(PROJECT_ROOT_DIR) + "/shaders/prefilterEnvMap.fs";
    s2 = spmgr->loadShaderFromFile(ShaderType::FragmentShader, path);
    if (s2 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    LOG_INFO("链接irrShaderProgram");
    spid = spmgr->createShaderProgram("prefilterEnvMap");
    prefilterShader = spmgr->getShaderProgram(spid);

    prefilterShader->attachShader(spmgr->getShader(s1));
    prefilterShader->attachShader(spmgr->getShader(s2));
    //Shader prefilterShader("2.2.2.cubemap.vs", "2.2.2.prefilter.fs");



    if (!prefilterShader->link()) {
        LOG_ERROR("ShaderProgram {} 链接失败", prefilterShader->name);
        exit(1);
    }
    glDeleteShader(s1);
    glDeleteShader(s2);

    //----------------加载brdf shader-----------------------
    path = std::string(PROJECT_ROOT_DIR) + "/shaders/brdf.vs";
    s1 = spmgr->loadShaderFromFile(ShaderType::VertexShader, path);
    if (s1 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    path = std::string(PROJECT_ROOT_DIR) + "/shaders/brdf.fs";
    s2 = spmgr->loadShaderFromFile(ShaderType::FragmentShader, path);
    if (s2 == UINT32_MAX) {
        LOG_ERROR("Shader {} 加载失败", path);
        exit(1);
    }

    LOG_INFO("链接irrShaderProgram");
    spid = spmgr->createShaderProgram("BRDFIntegrationMap");
    brdfShader = spmgr->getShaderProgram(spid);

    brdfShader->attachShader(spmgr->getShader(s1));
    brdfShader->attachShader(spmgr->getShader(s2));

    if (!brdfShader->link()) {
        LOG_ERROR("ShaderProgram {} 链接失败", brdfShader->name);
        exit(1);
    }
    glDeleteShader(s1);
    glDeleteShader(s2);
}
void IBLGenerator::setCubemapId(uint32_t cubemapIdt) {
    cubemapId = cubemapIdt;
}
void IBLGenerator::generateIBL(ResourceManager* resourceManager) {
    IBLData* iblData = new IBLData();
    iblData->cubemapId = cubemapId;
    iblData->irradianceId = cubemapToIrradiance(resourceManager);
    iblData->prefilterEnvMapId = createPrefilterEnvMap(resourceManager);
    iblData->BRDFIntegrationMapId = createBRDFIntegrationMap(resourceManager);
    resourceManager->setIBLData(iblData);

}

uint32_t IBLGenerator::cubemapToIrradiance(ResourceManager* resourceManager) {
    if (cubemapId == UINT32_MAX) {
        LOG_ERROR("未加载立方体贴图！");
        return UINT32_MAX;
    }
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

    // 确保帧缓冲完整
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        LOG_ERROR("Irradiance FBO not complete: 0x{:X}", status);
    }

    // pbr: solve diffuse integral by convolution to create an irradiance (cube)map.
    // -----------------------------------------------------------------------------
    irradianceConvolutionShader->use();
    irradianceConvolutionShader->setInt("environmentMap", 0);
    irradianceConvolutionShader->setMat4("projection", captureProjection);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapId);

    MeshGL* meshGL = resourceManager->getMeshGLByName("Cube");

    glViewport(0, 0, 32, 32);   // 配置viewport大小和要生成的纹理大小相同
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    for (unsigned int i = 0; i < 6; ++i)
    {
        irradianceConvolutionShader->setMat4("view", captureViews[i]);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, irradianceMap, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // render Cube
        glBindVertexArray(meshGL->vao);
        glDrawElements(GL_TRIANGLES, meshGL->indexCount, GL_UNSIGNED_INT, nullptr);
        glBindVertexArray(0);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    //CheckGLError("cubemapToIrradiance");


    return irradianceMap;
}

uint32_t IBLGenerator::createPrefilterEnvMap(ResourceManager* resourceManager) {
    // then re-configure capture framebuffer object and render screen-space quad with BRDF shader.
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    // 确保帧缓冲完整
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        LOG_ERROR("Irradiance FBO not complete: 0x{:X}", status);
    }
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

    MeshGL* meshGL = resourceManager->getMeshGLByName("Cube");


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


    return prefilterMap;

}

// renderQuad() renders a 1x1 XY quad in NDC
// -----------------------------------------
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

uint32_t IBLGenerator::createBRDFIntegrationMap(ResourceManager* resourceManager) {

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


    // then re-configure capture framebuffer object and render screen-space quad with BRDF shader.
    glBindFramebuffer(GL_FRAMEBUFFER, captureFBO);
    glBindRenderbuffer(GL_RENDERBUFFER, captureRBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, 512, 512);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, brdfLUTTexture, 0);

    // 确保帧缓冲完整
    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        LOG_ERROR("Irradiance FBO not complete: 0x{:X}", status);
    }

    glViewport(0, 0, 512, 512);
    brdfShader->use();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    ////glDisable(GL_CULL_FACE);
    MeshGL* meshGL = resourceManager->getMeshGLByName("Quad");

    //render Quad
    glBindVertexArray(meshGL->vao);
    glDrawElements(GL_TRIANGLES, meshGL->indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);

    //glEnable(GL_CULL_FACE);
    //renderQuad();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    //CheckGLError("createBRDFIntegrationMap");

    return brdfLUTTexture;
}
IBLGenerator::~IBLGenerator() {
    glDeleteFramebuffers(1, &captureFBO);   // 删除FBO
    glDeleteRenderbuffers(1, &captureRBO);  // 删除RBO
}
