#ifndef IMAGE_WRITER_H
#define IMAGE_WRITER_H

#include "../../include/config.h"
#include "../simulation/fluid_solver.h"

void save_ppm_frame(DensityField* dens, VelocityField* vel, int frame);

#endif