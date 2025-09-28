#include <string.h>
#include <math.h>
#include "boundary.h"

// 边界条件处理
void set_bnd(int b, float x[][N + 2]) {
    for (int i = 1; i <= N; i++) {
        x[0][i] = (b == 1) ? -x[1][i] : x[1][i];
        x[N + 1][i] = (b == 1) ? -x[N][i] : x[N][i];
        x[i][0] = (b == 2) ? -x[i][1] : x[i][1];
        x[i][N + 1] = (b == 2) ? -x[i][N] : x[i][N];
    }
    x[0][0] = 0.5f * (x[1][0] + x[0][1]);
    x[0][N + 1] = 0.5f * (x[1][N + 1] + x[0][N]);
    x[N + 1][0] = 0.5f * (x[N][0] + x[N + 1][1]);
    x[N + 1][N + 1] = 0.5f * (x[N][N + 1] + x[N + 1][N]);
}

// 线性方程组求解（Gauss-Seidel迭代）
void lin_solve(int b, float x[][N + 2], float x0[][N + 2], float a, float c) {
    for (int k = 0; k < 20; k++) {
        for (int i = 1; i <= N; i++) {
            for (int j = 1; j <= N; j++) {
                x[i][j] = (x0[i][j] + a * (x[i - 1][j] + x[i + 1][j] + 
                                           x[i][j - 1] + x[i][j + 1])) / c;
            }
        }
        set_bnd(b, x);
    }
}

// 扩散步骤
void diffuse(int b, float x[][N + 2], float x0[][N + 2], float diff) {
    float a = DT * diff * N * N;
    lin_solve(b, x, x0, a, 1 + 4 * a);
}

// 平流步骤（使用半拉格朗日法）
void advect(int b, float d[][N + 2], float d0[][N + 2], 
            float u[][N + 2], float v[][N + 2]) {
    float dt0 = DT * N;
    
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            // 回溯粒子位置
            float x = i - dt0 * u[i][j];
            float y = j - dt0 * v[i][j];
            
            // 限制在网格范围内
            if (x < 0.5f) x = 0.5f;
            if (x > N + 0.5f) x = N + 0.5f;
            if (y < 0.5f) y = 0.5f;
            if (y > N + 0.5f) y = N + 0.5f;
            
            // 双线性插值
            int i0 = (int)x, i1 = i0 + 1;
            int j0 = (int)y, j1 = j0 + 1;
            float s1 = x - i0, s0 = 1 - s1;
            float t1 = y - j0, t0 = 1 - t1;
            
            d[i][j] = s0 * (t0 * d0[i0][j0] + t1 * d0[i0][j1]) +
                      s1 * (t0 * d0[i1][j0] + t1 * d0[i1][j1]);
        }
    }
    set_bnd(b, d);
}

// 投影步骤（确保速度场无散）
void project(float u[][N + 2], float v[][N + 2], 
             float p[][N + 2], float div[][N + 2]) {
    // 计算散度
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            div[i][j] = -0.5f * (u[i + 1][j] - u[i - 1][j] + 
                                v[i][j + 1] - v[i][j - 1]) / N;
            p[i][j] = 0;
        }
    }
    set_bnd(0, div);
    set_bnd(0, p);
    
    // 求解压力泊松方程
    lin_solve(0, p, div, 1, 4);
    
    // 减去压力梯度
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) {
            u[i][j] -= 0.5f * N * (p[i + 1][j] - p[i - 1][j]);
            v[i][j] -= 0.5f * N * (p[i][j + 1] - p[i][j - 1]);
        }
    }
    set_bnd(1, u);
    set_bnd(2, v);
}