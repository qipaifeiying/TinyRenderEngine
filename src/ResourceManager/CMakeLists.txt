project(ResourceManager 
LANGUAGES CXX)

find_package(assimp CONFIG REQUIRED)

set(HEADERFILE
    "ResourceManager.h"
    "GPUResourceManager.h"
    "CPUResourceManager.h"
)

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "ResourceManager.cpp"
    "GPUResourceManager.cpp"
    "CPUResourceManager.cpp"
)

source_group("源文件" FILES ${SOURCEFILE}) 

set(ALL_FILES
    ${HEADERFILE}
    ${SOURCEFILE}
)

# 传入资源路径
# add_definitions(-D RESOURCE_DIR="${CMAKE_SOURCE_DIR}")

add_library(${PROJECT_NAME}
    STATIC
    ${ALL_FILES}
)

target_compile_definitions(${PROJECT_NAME}
    PUBLIC
    RESOURCE_DIR="${CMAKE_SOURCE_DIR}"
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GLAD_INCLUDE_PATH}
    ${CMAKE_SOURCE_DIR}/src
)

target_link_directories(${PROJECT_NAME}
    PRIVATE 
    ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>
)
target_link_libraries(${PROJECT_NAME}
    PUBLIC
    glad
    glm::glm
    assimp::assimp
    Utils
)
