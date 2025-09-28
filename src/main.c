#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "config.h"
#include "simulation/fluid_solver.h"
#include "io/file_io.h"
#include "io/image_writer.h"
#include "utils/progress.h"
#include "utils/timer.h"

int main() {
    printf("=== Fluid Dynamics Simulation ===\n");
    printf("Grid Size: %dx%d\n", N, N);
    printf("Total Frames: %d\n", FRAMES);
    
    // 初始化
    create_output_dir();
    Timer timer;
    timer_start(&timer);
    
    // 创建模拟器
    FluidSimulation* sim = fluid_simulation_create();
    if (!sim) {
        fprintf(stderr, "Error: Failed to create fluid simulation\n");
        return 1;
    }
    
    printf("Starting simulation...\n");
    
    // 主模拟循环
    for (int frame = 0; frame < FRAMES; frame++) {
        // 添加动态外力
        float time_factor = frame * 0.1f;
        fluid_simulation_add_force(sim, N/4, N/2, 
                                  sin(time_factor) * 0.8f, 
                                  cos(time_factor) * 0.5f);
        
        fluid_simulation_add_force(sim, 3*N/4, N/2,
                                  sin(time_factor + 3.14f) * 0.6f,
                                  cos(time_factor + 1.57f) * 0.7f);
        
        // 执行模拟步骤
        fluid_simulation_step(sim);
        
        // 保存输出
        save_ppm_frame(&sim->density, &sim->velocity, frame);
        
        // 定期保存速度场数据
        if (frame % 10 == 0) {
            save_velocity_data(&sim->velocity, frame);
        }
        
        // 显示进度
        if (frame % 10 == 0) {
            double elapsed = timer_elapsed(&timer);
            show_progress(frame, FRAMES, elapsed);
        }
    }
    
    // 清理
    fluid_simulation_destroy(sim);
    
    double total_elapsed = timer_elapsed(&timer);
    printf("\n\nSimulation completed in %.2f seconds!\n", total_elapsed);
    
    // 创建视频脚本
    create_video_script();
    printf("Video script created. Run './output_frames/create_video.sh' to generate video.\n");
    
    return 0;
}