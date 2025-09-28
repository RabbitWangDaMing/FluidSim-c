#ifndef FLUID_SOLVER_H
#define FLUID_SOLVER_H

#include "../../include/config.h"

typedef struct {
    float x[N + 2][N + 2];
    float y[N + 2][N + 2];
} VelocityField;

typedef struct {
    float d[N + 2][N + 2];
} DensityField;

typedef struct {
    VelocityField velocity;
    VelocityField velocity_prev;
    DensityField density;
    DensityField density_prev;
} FluidSimulation;

FluidSimulation* fluid_simulation_create(void);
void fluid_simulation_destroy(FluidSimulation* sim);
void fluid_simulation_step(FluidSimulation* sim);
void fluid_simulation_add_force(FluidSimulation* sim, int x, int y, float fx, float fy);

#endif