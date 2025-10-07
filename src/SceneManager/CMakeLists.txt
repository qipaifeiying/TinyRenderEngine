project(SceneManager 
LANGUAGES CXX)

set(HEADERFILE
    "SceneManager.h"
    "SceneObject.h"
    "Light.h"
)

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "SceneManager.cpp"
    "SceneObject.cpp"
    "Light.cpp"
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

# target_compile_definitions(${PROJECT_NAME}
#     PUBLIC RESOURCE_DIR="${CMAKE_SOURCE_DIR}/resources"
# )

target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GLAD_INCLUDE_PATH}
    ${CMAKE_SOURCE_DIR}/src
)

target_link_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC 
    Logger
    ResourceManager
)
