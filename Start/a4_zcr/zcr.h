#ifndef ZCR_H
#define ZCR_H

#include <stdint.h>

#define ZCR_OK            0
#define ZCR_ERR_TOO_FEW  -1  /* 负向过零不足 2 次，无法算间隔 */
#define ZCR_ERR_RANGE    -2  /* 频率不在 [50, fs] Hz */

/*
 * 负向过零测频。
 * 成功：返回 ZCR_OK，*freq_out 为估计频率。
 * 失败：返回上面的错误码，*freq_out 不要用。
 *
 * 负向过零：x[i-1] >= 0 且 x[i] < 0。
 * 只测负向时，相邻两次间隔 = 一个周期（不是半周期）。
 */
int zcr_freq(const int32_t *x, int n, int fs, double *freq_out);

#endif /* ZCR_H */
