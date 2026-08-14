#include "pearson.h"
#include <math.h>


double pearson(const int32_t *x, const int32_t *y, int n)
{

    double molecule = 0.0;
    double dx_to = 0.0;
    double dy_to = 0.0;
    double x_mean, y_mean;
    double x_to = 0.0;
    double y_to = 0.0;
    double dx = 0.0;
    double dy = 0.0;

    /* ------------------------------------------------------------------
     * TODO: 对照 00-A1-A5-start-plan.md §4 的公式，自己填。
     *
     * 建议分 4 步（全程用 double，int32 直接相乘会溢出）：
     *   1. 算均值 x̄、ȳ
     *   2. 中心化：dx = x[i]-x̄，dy = y[i]-ȳ
     *   3. 累加分子 Σ(dx*dy)，以及 Σ(dx²)、Σ(dy²)
     *   4. r = 分子 / sqrt(Σdx² * Σdy²)
     *
     * 分母为 0 时 return NAN;   （#include <math.h>）
     * ------------------------------------------------------------------ */
    for (int i = 0; i < n; i++) 
    {
        x_to +=  x[i];
        y_to +=  y[i];
    }

    x_mean = x_to / n;
    y_mean = y_to / n;

    

    for (int i = 0; i < n; i++) 
    {
        dx = (double)x[i] - x_mean;
        dy = (double)y[i] - y_mean;
        
        molecule += dx * dy;

        dx_to += dx * dx;
        dy_to += dy * dy;
    }

    double denominator = sqrt(dx_to) * sqrt(dy_to);

    if (denominator == 0.0)
    {
        return NAN;
    }

    double r = molecule / denominator;

    return r;
}
