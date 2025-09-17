cmake_minimum_required(VERSION 3.18.0) 
project(Shader LANGUAGES C CXX)

set(HEADERFILE
    "Shader.h"
    )

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "Shader.cpp"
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
    ${GLAD_INCLUDE_PATH}
    )