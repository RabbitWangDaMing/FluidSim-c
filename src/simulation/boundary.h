#ifndef BOUNDARY_H
#define BOUNDARY_H

#include "../../include/config.h"

void set_bnd(int b, float x[][N + 2]);
void lin_solve(int b, float x[][N + 2], float x0[][N + 2], float a, float c);
void diffuse(int b, float x[][N + 2], float x0[][N + 2], float diff);
void advect(int b, float d[][N + 2], float d0[][N + 2], 
            float u[][N + 2], float v[][N + 2]);
void project(float u[][N + 2], float v[][N + 2], 
             float p[][N + 2], float div[][N + 2]);

#endif