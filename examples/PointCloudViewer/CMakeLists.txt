cmake_minimum_required(VERSION 3.18.0)

project(PointCloudViewer LANGUAGES C CXX)

# 统一输出目录（所有子项目的库/可执行文件输出到bin目录），$<CONFIG> 生成模式debug/release
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>/examples)# 可执行文件
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>/examples)# 动态库
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>/examples)# 静态库

set(HEADERFILE
    "PointCloud.h"
    "OpenGLViewer.h"
    "PointType.h"
    "Shader.h"
    "Camera.h"
)

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "main.cpp"
    "PointCloud.cpp"
    "OpenGLViewer.cpp"
    "Camera.cpp"
    "Shader.cpp"
    # "${CMAKE_SOURCE_DIR}/libs/glad/src/glad.c"
)

source_group("源文件" FILES ${SOURCEFILE}) 

set(ALL_FILES
    ${HEADERFILE}
    ${SOURCEFILE}
)

# 传入项目根目录路径
# add_definitions(-D PROJECT_ROOT_DIR=\"${CMAKE_SOURCE_DIR}\")

add_executable(${PROJECT_NAME}
    ${ALL_FILES}
)

# 为特定目标添加宏定义（推荐）
target_compile_definitions(${PROJECT_NAME}
    PRIVATE PROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}"
)

target_include_directories(${PROJECT_NAME}
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GLAD_INCLUDE_PATH}
    ${GLFW_INCLUDE_PATH}
)
target_link_directories(${PROJECT_NAME}
    PRIVATE
    ${GLFW_LIBRARY_PATH}
)

target_link_libraries(${PROJECT_NAME}
    glfw3
    glad
    glm::glm
)
