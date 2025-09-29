// 使用std_image.h
#define STB_IMAGE_IMPLEMENTATION
 
#include "RenderEngine.h"


int main()
{
    RenderEngine re;

    re.startUp();

    re.render();

    re.shutDown();

    return 0;
}
