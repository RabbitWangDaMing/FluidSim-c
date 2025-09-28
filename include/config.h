#ifndef CONFIG_H
#define CONFIG_H

// 模拟参数
#define N 256          // 网格大小
#define DT 0.05f       // 时间步长
#define DIFF 0.0001f   // 扩散系数
#define VISC 0.00001f  // 粘性系数
#define FORCE 50.0f    // 外力强度
#define FRAMES 1000    // 总帧数

// 输出配置
#define OUTPUT_DIR "output_frames"
#define FRAME_RATE 30

#endif