#include <stdio.h>
#include <math.h>
#include "image_writer.h"

void save_ppm_frame(DensityField* dens, VelocityField* vel, int frame) {
    char filename[128];
    sprintf(filename, "%s/frame_%04d.ppm", OUTPUT_DIR, frame);
    
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: Cannot create file %s\n", filename);
        return;
    }
    
    fprintf(fp, "P6\n%d %d\n255\n", N, N);
    
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            // 基于密度和速度的颜色映射
            float density = fminf(1.0f, fmaxf(0.0f, dens->d[i][j]));
            
            // 计算速度大小用于颜色增强
            float speed = sqrtf(vel->x[i][j]*vel->x[i][j] + 
                               vel->y[i][j]*vel->y[i][j]);
            float speed_factor = fminf(1.0f, speed * 10.0f);
            
            // 蓝色到白色的颜色渐变
            unsigned char r = (unsigned char)(density * 100 + speed_factor * 155);
            unsigned char g = (unsigned char)(density * 100 + speed_factor * 155);
            unsigned char b = (unsigned char)(density * 200 + speed_factor * 55);
            
            fputc(r, fp);
            fputc(g, fp);
            fputc(b, fp);
        }
    }
    fclose(fp);
}