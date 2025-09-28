#include <stdio.h>
#include "progress.h"

void show_progress(int frame, int total_frames, double elapsed) {
    int bar_width = 50;
    float progress = (float)frame / total_frames;
    int pos = bar_width * progress;
    
    printf("\rSimulating: [");
    for (int i = 0; i < bar_width; i++) {
        if (i < pos) printf("=");
        else if (i == pos) printf(">");
        else printf(" ");
    }
    printf("] %d%% %d/%d frames (%.1fs)", 
           (int)(progress * 100), frame, total_frames, elapsed);
    fflush(stdout);
}