cmake_minimum_required(VERSION 3.18.0)

project(sdlTest LANGUAGES C CXX)

# 统一输出目录（所有子项目的库/可执行文件输出到bin目录），$<CONFIG> 生成模式debug/release
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>/examples)# 可执行文件
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>/examples)# 动态库
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>/examples)# 静态库

# find_package(SDL3 CONFIG REQUIRED)

add_executable(${PROJECT_NAME}
    "sdlTest.cpp"
)

target_include_directories(${PROJECT_NAME}
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_directories(${PROJECT_NAME}
    PRIVATE
    ${GLFW_LIBRARY_PATH}
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    SDL3::SDL3
)
