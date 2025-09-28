# 添加子目录
add_subdirectory(simulation)
add_subdirectory(io)
add_subdirectory(utils)

# 创建可执行文件
add_executable(fluid_simulation
    main.c
)

# 链接库
target_link_libraries(fluid_simulation
    simulation_lib
    io_lib
    utils_lib
    ${MATH_LIB}
)