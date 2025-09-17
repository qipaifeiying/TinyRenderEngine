//尝试用OpenGL将点云可视化

#include "OpenGLViewer.h"
#include "PointCloud.h"

int main()
{
    PointCloud pointCloud;
    //pointCloud.loadXYZRGBFile("data/ccap_brown_ns1.ply");
    pointCloud.loadXYZFile("data/ccap_n.ply");
    pointCloud.normalizeMaxD();

    //glviewer.initData();
    glviewer.initData(pointCloud);
    glviewer.initializeOpenGL();
    
    //通过GLFW注册函数至合适的回调
    glfwSetKeyCallback(glviewer.window, key_callback);
    glfwSetMouseButtonCallback(glviewer.window, mouse_button_callback);
    glfwSetCursorPosCallback(glviewer.window, cursor_position_callback);
    glfwSetScrollCallback(glviewer.window, scroll_callback);

    glviewer.BindVertexArray();
    glviewer.addShader();
    //cout << "正在绘制..." << endl;
    glviewer.paint();
    return 0;
}