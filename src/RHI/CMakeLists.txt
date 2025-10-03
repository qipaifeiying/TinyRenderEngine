project(RHI 
LANGUAGES CXX)

set(HEADERFILE
    "RHI.h"
)

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "RHI.cpp"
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
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC 
    glad
)
