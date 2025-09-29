# cmake_minimum_required(VERSION 3.18.0) 

project(DisplayManager

    LANGUAGES CXX
)


set(HEADERFILE
    "DisplayManager.h"
)

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "DisplayManager.cpp"
)

source_group("源文件" FILES ${SOURCEFILE}) 

set(ALL_FILES
    ${HEADERFILE}
    ${SOURCEFILE}
)
find_package(SDL3 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

add_library(${PROJECT_NAME} 
    STATIC 
    ${ALL_FILES}
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${GLAD_INCLUDE_PATH}
    ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(${PROJECT_NAME}
    PUBLIC 
    SDL3::SDL3
    imgui::imgui
    spdlog::spdlog
)