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

add_library(${PROJECT_NAME} STATIC
    ${ALL_FILES}
)

# # 跨平台符号导出配置
# if(WIN32)
#     # Windows平台：使用__declspec
#     target_compile_definitions(${PROJECT_NAME}
#         PRIVATE ${PROJECT_NAME}_EXPORTS  # 编译库时定义导出宏
#         INTERFACE ${PROJECT_NAME}_IMPORTS  # 引用库时定义导入宏
#     )
    
#     # 自动生成导出头文件（需要CMake 3.4+）
#     include(GenerateExportHeader)
#     generate_export_header(${PROJECT_NAME}
#         BASE_NAME ${PROJECT_NAME}
#         EXPORT_MACRO_NAME ${PROJECT_NAME}_API
#         EXPORT_FILE_NAME ${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}Export.h
#     )
# else()
#     # Linux/macOS平台：使用visibility属性
#     set_target_properties(${PROJECT_NAME} PROPERTIES
#         CXX_VISIBILITY_PRESET hidden
#         VISIBILITY_INLINES_HIDDEN ON
#     )
#     target_compile_definitions(${PROJECT_NAME}
#         PUBLIC ${PROJECT_NAME}_API=__attribute__((visibility("default")))
#     )
# endif()

# # 简单粗暴导出所有自动导出所有全局符号
# set_target_properties(${PROJECT_NAME} PROPERTIES
#     WINDOWS_EXPORT_ALL_SYMBOLS ON  # 自动导出所有全局符号
# )

target_include_directories(${PROJECT_NAME}
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GLFW_INCLUDE_PATH}
    ${CMAKE_SOURCE_DIR}/src
)
target_link_directories(${PROJECT_NAME}
    PUBLIC
    ${GLFW_LIBRARY_PATH}
)
target_link_libraries(${PROJECT_NAME} 
    PUBLIC
    glm::glm
    Logger
)
