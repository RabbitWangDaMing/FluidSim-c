#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "fluid_solver.h"
#include "boundary.h"

FluidSimulation* fluid_simulation_create(void) {
    FluidSimulation* sim = malloc(sizeof(FluidSimulation));
    if (sim) {
        memset(sim, 0, sizeof(FluidSimulation));
        
        // 添加初始密度
        for (int i = N/2 - 10; i <= N/2 + 10; i++) {
            for (int j = N/2 - 10; j <= N/2 + 10; j++) {
                if (i >= 1 && i <= N && j >= 1 && j <= N) {
                    float dx = i - N/2;
                    float dy = j - N/2;
                    float dist = sqrtf(dx*dx + dy*dy);
                    if (dist < 10) {
                        sim->density.d[i][j] = expf(-dist * 0.2f);
                    }
                }
            }
        }
    }
    return sim;
}

void fluid_simulation_destroy(FluidSimulation* sim) {
    free(sim);
}

static void density_step(DensityField* dens, DensityField* dens_prev, VelocityField* vel) {
    diffuse(0, dens_prev->d, dens->d, DIFF);
    advect(0, dens->d, dens_prev->d, vel->x, vel->y);
}

static void velocity_step(VelocityField* vel, VelocityField* vel_prev) {
    float u_temp[N + 2][N + 2], v_temp[N + 2][N + 2];
    float p_temp[N + 2][N + 2], div_temp[N + 2][N + 2];
    
    diffuse(1, u_temp, vel->x, VISC);
    diffuse(2, v_temp, vel->y, VISC);
    
     project(u_temp, v_temp, p_temp, div_temp);
    
    advect(1, vel_prev->x, u_temp, u_temp, v_temp);
    advect(2, vel_prev->y, v_temp, u_temp, v_temp);
    
    project(vel_prev->x, vel_prev->y, p_temp, div_temp);
    
     VelocityField temp = *vel;
    *vel = *vel_prev;
    *vel_prev = temp;
}

void fluid_simulation_step(FluidSimulation* sim) {
    velocity_step(&sim->velocity, &sim->velocity_prev);
    density_step(&sim->density, &sim->density_prev, &sim->velocity);
}

void fluid_simulation_add_force(FluidSimulation* sim, int x, int y, float fx, float fy) {
    for (int i = -2; i <= 2; i++) {
        for (int j = -2; j <= 2; j++) {
            int xi = x + i;
            int yj = y + j;
            if (xi >= 1 && xi <= N && yj >= 1 && yj <= N) {
                float weight = expf(-(i*i + j*j) / 2.0f);
                sim->velocity.x[xi][yj] += fx * FORCE * weight;
                sim->velocity.y[xi][yj] += fy * FORCE * weight;
                sim->density.d[xi][yj] += 0.5f * weight;
            }
        }
    }
}