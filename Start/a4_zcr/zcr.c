#include "zcr.h"

int zcr_freq(const int32_t *x, int n, int fs, double *freq_out)
{
    /* ------------------------------------------------------------------
     * TODO: 对照 00-A1-A5-start-plan.md §5，自己填。
     *
     * 1. 扫一遍，找出所有负向过零的下标 i
     *    （前一个点 >= 0，当前点 < 0）
     * 2. 至少要有 2 次，才能算间隔；否则 return ZCR_ERR_TOO_FEW
     * 3. 相邻过零下标相减，求平均间隔 avg_interval（单位：样本数）
     * 4. 只测负向：一次间隔就是一个周期
     *    f = fs / avg_interval
     *
     *    注意：文档写的 fs/(2*间隔) 是「正负过零都算」时的公式
     *    （那时间隔是半个周期）。这里只测负向，不要乘 2，
     *    否则 1 kHz 会变成 500 Hz。
     *
     * 5. f 必须落在 [50, fs] 内，否则 return ZCR_ERR_RANGE
     * 6. *freq_out = f;  return ZCR_OK;
     * ------------------------------------------------------------------ */
     int prev = -1;          /* 上一次负向过零的 i，还没有则为 -1 */
     int count = 0;
     double sum_gap = 0.0;   /* 间隔累加，有了两次过零才加 */
     
     for (int i = 1; i < n; i++) {
         if (x[i - 1] >= 0 && x[i] < 0) 
         {
             /* i 就是一次负向过零 */
             if (prev >= 0) {
                 sum_gap += (i - prev);  /* 和上一次的距离 */
                 count++;                /* 间隔个数，不是过零次数 */
             }
             prev = i;
         }
     }
    
}
