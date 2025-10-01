PROJECT(Utils
LANGUAGES CXX)

set(HEADERFILE
    "StringUtils.h"
    "Debug.h"
)

# 将这些头文件归类到"头文件"文件夹中（仅在IDE中可见） 
source_group("头文件" FILES ${HEADERFILE})

set( SOURCEFILE
    "StringUtils.cpp"
    "Debug.cpp"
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
)

target_link_directories(${PROJECT_NAME}
    PRIVATE 
    ${CMAKE_SOURCE_DIR}/bin/$<CONFIG>
)
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    glad
)