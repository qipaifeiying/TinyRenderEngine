cmake_minimum_required(VERSION 3.18.0) 
project(MyRenderEngine LANGUAGES C CXX)

set(HEADERFILE
    "PointCloud.h"
    "OpenGLViewer.h"
    "PointType.h"
    )

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "main.cpp"
    "PointCloud.cpp"
    "OpenGLViewer.cpp"
    # "${CMAKE_SOURCE_DIR}/libs/glad/src/glad.c"
    )

source_group("源文件" FILES ${SOURCEFILE}) 

set(ALL_FILES
    ${HEADERFILE}
    ${SOURCEFILE}
    )

add_executable(${PROJECT_NAME}
    ${ALL_FILES}
    )

target_include_directories(${PROJECT_NAME}
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GLAD_INCLUDE_PATH}
    ${GLM_INCLUDE_PATH}
    ${GLFW_INCLUDE_PATH}
    )

target_link_directories(${PROJECT_NAME}
    PRIVATE 
    ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>
    # ${GLM_LIBRARY_PATH}
    )
target_link_libraries(${PROJECT_NAME}
    glfw3
    glad
    Camera
    Shader
    )
