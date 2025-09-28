#include "timer.h"

void timer_start(Timer* timer) {
    timer->start_time = clock();
}

double timer_elapsed(Timer* timer) {
    return (double)(clock() - timer->start_time) / CLOCKS_PER_SEC;
}