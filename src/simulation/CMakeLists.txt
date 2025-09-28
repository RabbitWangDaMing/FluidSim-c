# 流体模拟库
add_library(simulation_lib
    fluid_solver.c
    boundary.c
)

target_include_directories(simulation_lib
    PRIVATE ${CMAKE_SOURCE_DIR}/include
)