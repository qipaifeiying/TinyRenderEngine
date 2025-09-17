cmake_minimum_required(VERSION 3.18.0) 
project(Camera LANGUAGES CXX)

set(HEADERFILE
    "Camera.h"
    )

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "Camera.cpp"
    )

source_group("源文件" FILES ${SOURCEFILE}) 

set(ALL_FILES
    ${HEADERFILE}
    ${SOURCEFILE}
    )

add_library(${PROJECT_NAME} SHARED
    ${ALL_FILES}
    )

target_include_directories(${PROJECT_NAME}
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GLFW_INCLUDE_PATH}
    ${GLM_INCLUDE_PATH}
    )