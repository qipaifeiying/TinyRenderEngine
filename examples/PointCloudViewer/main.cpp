//尝试用OpenGL将点云可视化

#include "OpenGLViewer.h"
#include "PointCloud.h"
//#include <filesystem>
int main()
{
    //// 获取并打印当前路径
    //std::filesystem::path currentPath = std::filesystem::current_path();
    //std::cout << "当前路径（Working Directory）：" << currentPath << std::endl;
    ////return 0;

    PointCloud pointCloud;
    //pointCloud.loadXYZRGBFile("data/ccap_brown_ns1.ply");
    pointCloud.loadXYZFile(std::string(PROJECT_ROOT_DIR)+"\\resources\\PointCloud\\bun_zipper_res4.ply");
    pointCloud.normalizeMaxD();

    //glviewer.initData();
    glviewer.initData(pointCloud);
    glviewer.initializeOpenGL();
    // 3. 确认OpenGL函数可用
    if (glCreateShader == nullptr) {
        cerr << "OpenGL函数未正确加载!" << endl;
        return -1;
    }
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