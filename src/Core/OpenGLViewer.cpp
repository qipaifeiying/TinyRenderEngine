#include "OpenGLViewer.h"


OpenGLViewer::OpenGLViewer() {
    pSize = 1;                                  //绘制点大小，默认为1
    offset = glm::vec3(0.0, 0.0, 0.0);          //点云的平移向量
    model = glm::mat4(1);                       //模型矩阵
    pointNum = 36*5;
    //addShader();
}
void OpenGLViewer::initializeOpenGL() {
    glfwInit();
    //使用的OpenGL版本是3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);//告诉glfwOpenGL主版本3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);//告诉glfwOpenGL次版本3
    //使用核心模式
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 告诉glfw使用包含四个样本的多重采样缓冲，现在再调用glfwCreateWindow创建渲染窗口时，
    // 每个屏幕坐标就会使用一个包含4个子采样点的颜色缓冲了。GLFW会自动创建一个每像素4个子采样
    // 点的深度和样本缓冲。这也意味着所有缓冲的大小都增长了4倍。
    //glfwWindowHint(GLFW_SAMPLES, 4);
    // 还需要调用glEnable并启用GL_MULTISAMPLE，来启用多重采样。在大多数OpenGL的驱动上，
    // 多重采样都是默认启用的，所以这个调用可能会有点多余，但显式地调用一下会更保险一点。
    // 这样子不论是什么OpenGL的实现都能够正常启用多重采样了。


    //设置是否允许调整窗口
    glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);
    //glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    //创建一个窗口对象
    window = glfwCreateWindow(WIDTH, HEIGHT, "LearnOpenGL", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        //return -1;
    }

    //通知GLFW将我们窗口的上下文设置为当前线程的主上下文
    glfwMakeContextCurrent(window);
    // 将当前对象指针存储到窗口的用户数据中，为了回调函数可以访问非静态成员
    glfwSetWindowUserPointer(window, this);

    //初始化glad
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }

    //glEnable(GL_MULTISAMPLE);
    glEnable(GL_DEPTH_TEST);

    //通过GLFW注册函数至合适的回调
    glfwSetKeyCallback(window, &OpenGLViewer::static_key_callback);
    glfwSetMouseButtonCallback(window, &OpenGLViewer::static_mouse_button_callback);
    glfwSetCursorPosCallback(window, &OpenGLViewer::static_cursor_position_callback);
    glfwSetScrollCallback(window, &OpenGLViewer::static_scroll_callback);

    addShader();
}

void OpenGLViewer::addShader() {

    shader=Shader(std::string(PROJECT_ROOT_DIR)+"/shaders/anti_aliasing.vs", std::string(PROJECT_ROOT_DIR)+"/shaders/anti_aliasing.fs");
    screenShader=Shader(std::string(PROJECT_ROOT_DIR)+"/shaders/aa_post.vs", std::string(PROJECT_ROOT_DIR)+"/shaders/aa_post.fs");

    float cubeVertices[] = {
        // positions       
        -0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,

        -0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,

        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,

         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,

        -0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f, -0.5f, -0.5f,

        -0.5f,  0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f, -0.5f
    };
    float quadVertices[] = {   // vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
        // positions   // texCoords
        -1.0f,  1.0f,  0.0f, 1.0f,
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,

        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };

    // 设置 cube VAO
    //unsigned int cubeVAO, cubeVBO;
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), &cubeVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    // 设置 screen VAO
    //unsigned int quadVAO, quadVBO;
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    // 配置 MSAA 帧缓冲
    //unsigned int framebuffer;
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    // 创建一个多采样颜色附件纹理
    //unsigned int textureColorBufferMultiSampled;
    glGenTextures(1, &textureColorBufferMultiSampled);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, textureColorBufferMultiSampled);
    glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, 4, GL_RGB, WIDTH, HEIGHT, GL_TRUE);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_MULTISAMPLE, textureColorBufferMultiSampled, 0);
    // 创建一个多重采样渲染缓冲
    //unsigned int rbo;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_DEPTH24_STENCIL8, WIDTH, HEIGHT);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // 配置第二个帧缓冲
    //unsigned int intermediateFBO;
    glGenFramebuffers(1, &intermediateFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, intermediateFBO);
    // 创建一个颜色纹理附件
    //unsigned int screenTexture;
    glGenTextures(1, &screenTexture);
    glBindTexture(GL_TEXTURE_2D, screenTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, WIDTH, HEIGHT, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, screenTexture, 0);	// we only need a color buffer

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: Intermediate framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // shader 配置
    // --------------------
    screenShader.Use();
    screenShader.setInt("screenTexture", 0);

}
void OpenGLViewer::paint() {
    //投影矩阵
    glm::mat4 projection = glm::perspective((float)glm::radians(camera.fov), WIDTH * 1.0f / HEIGHT, 0.1f, 1000.0f);

    float angleCustom = glm::radians(45.0f);
    glm::vec3 customAxis = glm::normalize(glm::vec3(1.0f, 1.0f, 1.0f)); // 自定义轴需要归一化
    model = glm::rotate(glm::mat4(1.0f), angleCustom, customAxis);


    while (!glfwWindowShouldClose(window))
    {
        //从glfw获取宽和高
        glfwGetFramebufferSize(window, &width, &height);
        //设置视口的大小
        glViewport(0, 0, width, height);

        //事件处理函数
        glfwPollEvents();

        glClearColor(0.0, 0.0, 0.0, 1.0);
        //清空屏幕和深度缓冲
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        // 1. 正常绘制到多重采样缓冲
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
	
        shader.Use();
        shader.setMat4("projection", projection);
        shader.setMat4("view", camera.get_view_matrix());
        shader.setMat4("model", model);

        glBindVertexArray(cubeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // 2. now blit multisampled buffer(s) to normal colorbuffer of intermediate FBO. Image is stored in screenTexture
        glBindFramebuffer(GL_READ_FRAMEBUFFER, framebuffer);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, intermediateFBO);
        glBlitFramebuffer(0, 0, WIDTH, HEIGHT, 0, 0, WIDTH, HEIGHT, GL_COLOR_BUFFER_BIT, GL_NEAREST);

        // 3. now render quad with scene's visuals as its texture image
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glDisable(GL_DEPTH_TEST);

        // draw Screen quad
        screenShader.Use();
        glBindVertexArray(quadVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, screenTexture); // use the now resolved color attachment as the quad's texture
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glfwSwapBuffers(window);

    }

    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &cubeVBO);
    //释放删除之前分配的资源
    glfwTerminate();
}

// 静态回调函数：仅负责转发事件
void OpenGLViewer::static_key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    // 从窗口中取回类实例指针
    OpenGLViewer* viewer = static_cast<OpenGLViewer*>(glfwGetWindowUserPointer(window));

    // 若指针有效，则调用非静态处理函数
    if (viewer) {
        viewer->key_callback(window, key, scancode, action, mods);
    }
}
void OpenGLViewer::key_callback(GLFWwindow* window, int key, int scannode, int action, int mode)
{
    if (action == GLFW_PRESS) {
        switch (key)
        {
        case GLFW_KEY_ESCAPE:
            // 当用户按下ESC键,我们设置window窗口的WindowShouldClose属性为true
            glfwSetWindowShouldClose(window, GL_TRUE);
            std::cout << "ESC" << std::endl;
            break;
        case GLFW_KEY_RIGHT_BRACKET:
            //GLFW_KEY_RIGHT_BRACKET /* ] */ 按下]键增加点的大小
            pSize += 2;
            std::cout << "点的大小为：" << pSize << std::endl;
            break;
        case GLFW_KEY_LEFT_BRACKET:
            //GLFW_KEY_RIGHT_BRACKET /* ] */ 按下[键减小点的大小
            if (pSize - 2 > 0)
            {
                pSize -= 2;
                std::cout << "点的大小为：" << pSize << std::endl;
            }
            break;

        default:
            break;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !bloomKeyPressed)
    {
        std::cout << "space" << std::endl;
        bloom = !bloom;
        bloomKeyPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE)
    {
        bloomKeyPressed = false;
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        if (exposure > 0.0f)
            exposure -= 0.5f;
        else
            exposure = 0.0f;
        std::cout << "q" <<" exposure:"<<exposure<< std::endl;
    }
    else if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        exposure += 0.5f;
        std::cout << "e" << " exposure:" << exposure << std::endl;

    }
}
void OpenGLViewer::static_mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    // 从窗口中取回类实例指针
    OpenGLViewer* viewer = static_cast<OpenGLViewer*>(glfwGetWindowUserPointer(window));

    // 若指针有效，则调用非静态处理函数
    if (viewer) {
        viewer->mouse_button_callback(window, button, action, mods);
    }
}

void OpenGLViewer::mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    double xpos, ypos;

    //鼠标进入视窗
    bool enter = glfwGetWindowAttrib(window, GLFW_HOVERED);
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS && enter) {
        glfwGetCursorPos(window, &xpos, &ypos);
        lastx = xpos;
        lasty = ypos;
    }
}
void OpenGLViewer::static_cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    // 从窗口中取回类实例指针
    OpenGLViewer* viewer = static_cast<OpenGLViewer*>(glfwGetWindowUserPointer(window));

    // 若指针有效，则调用非静态处理函数
    if (viewer) {
        viewer->cursor_position_callback(window, xpos,ypos);
    }
}

void OpenGLViewer::cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    //偏移量
    GLfloat xoffset, yoffset;
    //获取鼠标状态press|release
    int state = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);
    //获取ctrl键状态
    int ctrl = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL);
    xoffset = xpos - lastx;
    yoffset = lasty - ypos;

    if (state == GLFW_PRESS)
    {
        if (ctrl == GLFW_PRESS) {
            //平移相机
            //camera.move(xoffset, yoffset);
            //移动点云

            offset = glm::vec3(xoffset * camera.moveSensitivity, yoffset * camera.moveSensitivity, 0);
            glm::mat4 temp(1);
            temp = glm::translate(temp, offset);
            model = temp * model;
        }
        else {
            //将鼠标位置转换到世界坐标系中
            glm::vec3 lastCursorPos = glm::normalize(glm::vec3(lastx * 2.0 / width - 1, 1 - 2.0 * lasty / height, 2));
            glm::vec3 curCursorPos = glm::normalize(glm::vec3(xpos * 2.0 / width - 1, 1 - 2.0 * ypos / height, 2));
            //glm::vec3 lastCursorPos = glm::vec3(lastx * 2.0 / width - 1, 1 - 2.0 * lasty / height, 2);
            //glm::vec3 curCursorPos = glm::vec3(xpos * 2.0 / width - 1, 1 - 2.0 * ypos / height, 2);
            //std::cout << "lastCursorPos:" << lastCursorPos.x << "," << lastCursorPos.y << "," << lastCursorPos.z << std::endl;
            //std::cout << "curCursorPos:" << curCursorPos.x << "," << curCursorPos.y << "," << curCursorPos.z << std::endl;
            
            // 如果两帧之间鼠标位置不变则不旋转
            if (lastCursorPos == curCursorPos) {
                return;
            }
            //旋转轴
            glm::vec3 rotationAxis = glm::normalize(glm::cross(lastCursorPos, curCursorPos));
            //std::cout << "rotationAxis:" << rotationAxis.x << "," << rotationAxis.y << "," << rotationAxis.z << std::endl;
            float cursorMoveDis = sqrt(xoffset * xoffset + yoffset * yoffset);
            float angle = cursorMoveDis * 0.5;
            //注意变换矩阵相乘的顺序，变换是从右向左依次进行对应矩阵的变换
            
            glm::mat4 temp(1);
            temp = glm::rotate(temp, glm::radians(angle), rotationAxis);
            //std::cout << angle  << std::endl;
            model = temp * model;
            //printMatrix4(glviewer.model);
            //std::cout << "angle:" << angle << std::endl;
        }
    }
    lastx = xpos;
    lasty = ypos;
}
void OpenGLViewer::static_scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    // 从窗口中取回类实例指针
    OpenGLViewer* viewer = static_cast<OpenGLViewer*>(glfwGetWindowUserPointer(window));

    // 若指针有效，则调用非静态处理函数
    if (viewer) {
        viewer->cursor_position_callback(window, xoffset, yoffset);
    }
}

void OpenGLViewer::scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    //鼠标进入视窗
    bool enter = glfwGetWindowAttrib(window, GLFW_HOVERED);
    if (enter) {
        camera.process_scroll(yoffset);
    }
}
// 打印矩阵
void printMatrix4(const glm::mat4 matrix) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}
// 加载纹理
unsigned int loadTexture(std::string path) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    int width, height, nrComponents;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrComponents, 0);

    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}