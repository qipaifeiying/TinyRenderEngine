/* 
* glad
* 添加灯光
* 冯氏光照
* 定义加载纹理函数
* 点光源和光照衰减
* 实例化
*/ 

//使用std_image.h
#define STB_IMAGE_IMPLEMENTATION

#include <SDL3/SDL.h>
#include <iostream>
//#include "RenderEngine.h"

//OpenGLViewer glviewer;
int main()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cout << "Failed to initialize SDL. Error: " << SDL_GetError();
        
        return  1;
    }
    //RenderEngine re;
    //re.startUp();
    ////glviewer.initializeOpenGL();
    //// 
    ////glviewer.addShader();
    //re.render();

    //re.shutDown();
    return 0;
}