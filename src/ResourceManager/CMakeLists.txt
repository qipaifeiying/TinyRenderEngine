project(ResourceManager 
LANGUAGES CXX)

find_package(assimp CONFIG REQUIRED)

set(HEADERFILE
    "ResourceManager.h"
    "GPUResourceManager.h"
    "ModelManager.h"
    "MeshManager.h"
    "TextureManager.h"
    "Cubemap.h"
    "Mesh.h"
    "Primetive.h"
    "IBL.h"
)

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "ResourceManager.cpp"
    "GPUResourceManager.cpp"
    "ModelManager.cpp"
    "MeshManager.cpp"
    "TextureManager.cpp"
    "Cubemap.cpp"
    "Mesh.cpp"
    "Primetive.cpp"
    "IBL.cpp"
)

source_group("源文件" FILES ${SOURCEFILE}) 

set(ALL_FILES
    ${HEADERFILE}
    ${SOURCEFILE}
)


add_library(${PROJECT_NAME}
    STATIC
    ${ALL_FILES}
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GLAD_INCLUDE_PATH}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/libs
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
    Logger
    Utils
    ShaderProgramManager
)
