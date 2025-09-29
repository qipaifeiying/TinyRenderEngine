// 使用std_image.h
#define STB_IMAGE_IMPLEMENTATION
 
#include "RenderEngine.h"
#include <Windows.h>
//#include <spdlog/spdlog.h>

int main()
{
    //设置控制台输出为utf8编码（Windows）
    SetConsoleOutputCP(CP_UTF8);

    RenderEngine re;

    re.startUp();

    re.render();

    re.shutDown();

    return 0;
}
