#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "file_io.h"

void create_output_dir(void) {
    struct stat st = {0};
    if (stat(OUTPUT_DIR, &st) == -1) {
        mkdir(OUTPUT_DIR, 0755);
    }
}

void save_velocity_data(VelocityField* vel, int frame) {
    char filename[128];
    sprintf(filename, "%s/velocity_%04d.dat", OUTPUT_DIR, frame);
    
    FILE* fp = fopen(filename, "w");
    if (!fp) return;
    
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            fprintf(fp, "%d %d %f %f\n", i, j, vel->x[i][j], vel->y[i][j]);
        }
    }
    fclose(fp);
}

void create_video_script(void) {
    char script_path[128];
    sprintf(script_path, "%s/create_video.sh", OUTPUT_DIR);
    
    FILE* fp = fopen(script_path, "w");
    if (!fp) return;
    
    fprintf(fp, "#!/bin/bash\n");
    fprintf(fp, "echo 'Creating video from frames...'\n");
    fprintf(fp, "ffmpeg -y -framerate %d -i frame_%%04d.ppm -c:v libx264 -pix_fmt yuv420p fluid_simulation.mp4\n", FRAME_RATE);
    fprintf(fp, "echo 'Video created: fluid_simulation.mp4'\n");
    fprintf(fp, "echo 'Creating GIF...'\n");
    fprintf(fp, "ffmpeg -y -i fluid_simulation.mp4 -vf 'fps=15,scale=512:-1:flags=lanczos' fluid_simulation.gif\n");
    fprintf(fp, "echo 'GIF created: fluid_simulation.gif'\n");
    
    fclose(fp);
    chmod(script_path, 0755);
}