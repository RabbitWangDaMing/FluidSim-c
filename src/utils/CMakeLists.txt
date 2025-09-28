# 工具库
add_library(utils_lib
    progress.c
    timer.c
)

target_include_directories(utils_lib
    PRIVATE ${CMAKE_SOURCE_DIR}/include
)