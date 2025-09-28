# IO库
add_library(io_lib
    file_io.c
    image_writer.c
)

target_include_directories(io_lib
    PRIVATE ${CMAKE_SOURCE_DIR}/include
)