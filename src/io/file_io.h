#ifndef FILE_IO_H
#define FILE_IO_H

#include <sys/stat.h>
#include "../../include/config.h"
#include "../simulation/fluid_solver.h"

void create_output_dir(void);
void save_velocity_data(VelocityField* vel, int frame);
void create_video_script(void);

#endif