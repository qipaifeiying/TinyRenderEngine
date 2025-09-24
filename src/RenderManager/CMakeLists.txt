project(RenderManager 
LANGUAGES CXX)

set(HEADERFILE
    "RenderManager.h"
    "Shader.h"
)

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "RenderManager.cpp"
    "Shader.cpp"
)

source_group("源文件" FILES ${SOURCEFILE}) 

set(ALL_FILES
    ${HEADERFILE}
    ${SOURCEFILE}
)

# 传入项目根目录路径
# add_definitions(-D PROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}")

add_library(${PROJECT_NAME}
    STATIC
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
    ${CMAKE_SOURCE_DIR}/src
)

target_link_directories(${PROJECT_NAME}
    PUBLIC
    ${GLAD_LIBRARY_PATH}
    ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>
)
target_link_libraries(${PROJECT_NAME}
    glad
    glm::glm
)