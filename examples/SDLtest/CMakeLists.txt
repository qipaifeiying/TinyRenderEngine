cmake_minimum_required(VERSION 3.18.0)

project(sdlTest LANGUAGES C CXX)

# find_package(SDL3 CONFIG REQUIRED)

add_executable(${PROJECT_NAME}
    "sdlTest.cpp"
)

# 设置分组：将库归类到 "examples" 文件夹下
set_property(TARGET ${PROJECT_NAME} PROPERTY FOLDER "examples")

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
