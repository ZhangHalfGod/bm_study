#ifndef PEARSON_H
#define PEARSON_H

#include <stdint.h>

/*
 * 皮尔逊相关系数 r ∈ [-1, 1]
 *
 *   r = Σ((x−x̄)(y−ȳ)) / sqrt( Σ(x−x̄)² · Σ(y−ȳ)² )
 *
 * 分母为 0（两路全零或至少一路没有变化）时返回 NAN，不要除零。
 */
double pearson(const int32_t *x, const int32_t *y, int n);

#endif /* PEARSON_H */
