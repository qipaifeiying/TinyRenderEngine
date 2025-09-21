#include "OpenGLViewer.h"
OpenGLViewer glviewer;

OpenGLViewer::OpenGLViewer() {
    pSize = 2;                                  //绘制点大小，默认为2
    offset = glm::vec3(0.0, 0.0, 0.0);          //点云的平移向量
    model = glm::mat4(1);                       //模型矩阵
    pointNum = 8;                               //点的数量
    propertyNum = 3;                            //点的属性长度
}

void OpenGLViewer::initData() {
    vertices = new GLfloat[pointNum * propertyNum]{
    -0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 0.0f
    };
}
void OpenGLViewer::initData(PointCloud pc) {
    pointNum = pc.size;
    vertices = new GLfloat[pointNum * propertyNum];
    int j = 0;
    for (int i = 0; i < pointNum * propertyNum; i+= propertyNum)
    {
        vertices[i] = pc.points[j].x;
        vertices[i + 1] = pc.points[j].y;
        vertices[i + 2] = pc.points[j].z;
        //vertices[i + 3] = pc.points[j].r / 255.0f;
        //vertices[i + 4] = pc.points[j].g / 255.0f;
        //vertices[i + 5] = pc.points[j].b / 255.0f;
        j++;
    }
}
void OpenGLViewer::initializeOpenGL() {
    glfwInit();
    //使用的OpenGL版本是3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);//告诉glfwOpenGL主版本3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);//告诉glfwOpenGL次版本3
    //使用核心模式
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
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

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        //return -1;
    }
}

void OpenGLViewer::BindVertexArray() {
    //使用glGenBuffers函数和一个缓冲ID生成一个顶点缓冲对象VBO和顶点数组对象VAO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    //绑定VAO
    glBindVertexArray(VAO);

    //使用glBindBuffer函数把新创建的缓冲绑定到GL_ARRAY_BUFFER目标上
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    /*
    把之前定义的顶点数据复制到缓冲的内存
    第一个参数是目标缓冲的类型
    第二个参数指定传输数据的大小(以字节为单位)
    第三个参数是我们希望发送的实际数据
    第四个参数指定了我们希望显卡如何管理给定的数据
    有三种形式：
    GL_STATIC_DRAW ：数据不会或几乎不会改变。
    GL_DYNAMIC_DRAW：数据会被改变很多。
    GL_STREAM_DRAW ：数据每次绘制时都会改变。
    */
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat)* pointNum * propertyNum, vertices, GL_STATIC_DRAW);


    //设置顶点位置属性指针
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, propertyNum * sizeof(GLfloat), (GLvoid*)0);

    //启用顶点属性
    glEnableVertexAttribArray(0);

    ////设置顶点颜色属性指针
    //glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, propertyNum * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat)));
    //glEnableVertexAttribArray(1);

    //解绑VAO
    glBindVertexArray(0);

}

void OpenGLViewer::addShader() {
    std::string vShaderPath = std::string(PROJECT_ROOT_DIR)+"/examples/PointCloudViewer/shaders/default.vs";
    std::string fShaderPath = std::string(PROJECT_ROOT_DIR)+"/examples/PointCloudViewer/shaders/default.fs";
    if (glfwGetCurrentContext() != glviewer.window) {
        cerr << "上下文未激活或已切换！" << endl;
        exit(1);
    }
    shader=Shader(vShaderPath, fShaderPath);

    //配置OpenGL如何绘制图元默认是GL_FILL,GL_LINE,GL_POINT
    //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    //观察矩阵
    //glm::mat4 view(1);
    //view = glm::translate(view, glm::vec3(0, 0, -10.0));


    //获取变量地址
    
    modelLoc = glGetUniformLocation(shader.Program, "model");
    viewLoc = glGetUniformLocation(shader.Program, "view");
    projectionLoc = glGetUniformLocation(shader.Program, "projection");

    glEnable(GL_DEPTH_TEST);

}
void OpenGLViewer::paint() {
    
    while (!glfwWindowShouldClose(window))
    {
        //从glfw获取宽和高
        glfwGetFramebufferSize(window, &width, &height);
        //设置视口的大小
        glViewport(0, 0, width, height);

        //事件处理函数
        glfwPollEvents();

        //更新点的大小
        glPointSize(pSize);

        //渲染指令
        //设置清空屏幕的颜色默认黑色
        glClearColor(0.2, 0.3, 0.3, 1.0);
        //清空屏幕和深度缓冲
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //相机（观察）位置
        glm::mat4 view;
        view = camera.get_view_matrix();
        //view = glm::lookAt(cameraPos, glm::vec3(0.0, 0.0, 0.0), worldUp);
        //投影矩阵
        glm::mat4 projection = glm::perspective((float)glm::radians(camera.fov), WIDTH * 1.0f / HEIGHT, 0.1f, 100.0f);;

        //绘制三角形
        //激活着色器程序对象
        shader.Use();
        //model = glm::rotate(model, (float)glm::radians(glfwGetTime()/1000), glm::vec3(1.0f, 0.3f, 0.5f));

        //给着色器中变量传值
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

        //绑定顶点数组对象
        glBindVertexArray(VAO);

        //glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        //绘制模式
        //glDrawArrays(GL_TRIANGLES, 0, 36);
        glDrawArrays(GL_POINTS, 0, pointNum);

        //解绑顶点数组对象
        glBindVertexArray(0);

        //使用双缓冲绘制窗口
        glfwSwapBuffers(window);
    }
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    //释放删除之前分配的资源
    glfwTerminate();
}

void key_callback(GLFWwindow* window, int key, int scannode, int action, int mode)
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
            //GLFW_KEY_RIGHT_BRACKET /* { */ 按下}键增加点的大小
            glviewer.pSize += 2;
            std::cout << L"点的大小为：" << glviewer.pSize << std::endl;
            break;
        case GLFW_KEY_LEFT_BRACKET:
            //GLFW_KEY_RIGHT_BRACKET /* } */ 按下{键减小点的大小
            if (glviewer.pSize - 2 > 0)
            {
                glviewer.pSize -= 2;
                std::cout << L"点的大小为：" << glviewer.pSize << std::endl;
            }
            break;
        case GLFW_KEY_SPACE:
            //空格键复位
            glviewer.pSize = 2;                                  //绘制点大小，默认为2
            glviewer.offset = glm::vec3(0.0, 0.0, 0.0);          //点云的平移向量
            glviewer.model = glm::mat4(1);                       //模型矩阵

            glviewer.camera.init();
            break;
        default:
            break;
        }
    }
}
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    double xpos, ypos;

    //鼠标进入视窗
    bool enter = glfwGetWindowAttrib(window, GLFW_HOVERED);
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS && enter) {
        glfwGetCursorPos(window, &xpos, &ypos);
        glviewer.lastx = xpos;
        glviewer.lasty = ypos;
    }
}
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    //偏移量
    GLfloat xoffset, yoffset;
    //获取鼠标状态press|release
    int state = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT);
    //获取ctrl键状态
    int ctrl = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL);
    xoffset = xpos - glviewer.lastx;
    yoffset = glviewer.lasty - ypos;

    if (state == GLFW_PRESS)
    {
        if (ctrl == GLFW_PRESS) {
            //平移相机
            //camera.move(xoffset, yoffset);
            //移动点云

            glviewer.offset = glm::vec3(xoffset * glviewer.camera.moveSensitivity, yoffset * glviewer.camera.moveSensitivity, 0);
            glm::mat4 temp(1);
            temp = glm::translate(temp, glviewer.offset);
            glviewer.model = temp * glviewer.model;
        }
        else {
            //将鼠标位置转换到世界坐标系中
            glm::vec3 lastCursorPos = glm::normalize(glm::vec3(glviewer.lastx * 2.0 / glviewer.width - 1, 1 - 2.0 * glviewer.lasty / glviewer.height, 3));
            glm::vec3 curCursorPos = glm::normalize(glm::vec3(xpos * 2.0 / glviewer.width - 1, 1 - 2.0 * ypos / glviewer.height, 3));
            //glm::vec3 lastCursorPos = glm::vec3(glviewer.lastx * 2.0 / glviewer.width - 1, 1 - 2.0 * glviewer.lasty / glviewer.height, 3);
            //glm::vec3 curCursorPos = glm::vec3(xpos * 2.0 / glviewer.width - 1, 1 - 2.0 * ypos / glviewer.height, 3);
            //std::cout << "lastCursorPos:" << lastCursorPos.x << "," << lastCursorPos.y << "," << lastCursorPos.z << std::endl;
            //std::cout << "curCursorPos:" << curCursorPos.x << "," << curCursorPos.y << "," << curCursorPos.z << std::endl;

            //旋转轴
            glm::vec3 rotationAxis = glm::normalize(glm::cross(lastCursorPos, curCursorPos));
            //std::cout << "rotationAxis:" << rotationAxis.x << "," << rotationAxis.y << "," << rotationAxis.z << std::endl;
            float cursorMoveDis = sqrt(xoffset * xoffset + yoffset * yoffset);

            //防止因为鼠标移动距离过近导致的无效rotationAxis
            if (cursorMoveDis > 1e-6) { 
                float angle = cursorMoveDis * 0.5;
                //注意变换矩阵相乘的顺序，变换是从右向左依次进行对应矩阵的变换
                glm::mat4 temp(1);
                temp = glm::rotate(temp, glm::radians(angle), rotationAxis);
                glviewer.model = temp * glviewer.model;
            }
            //std::cout << "angle:" << angle << std::endl;
        }
    }
    glviewer.lastx = xpos;
    glviewer.lasty = ypos;
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    //鼠标进入视窗
    bool enter = glfwGetWindowAttrib(window, GLFW_HOVERED);
    if (enter) {
        glviewer.camera.process_scroll(yoffset);
    }
}
