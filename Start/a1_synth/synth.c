#include "synth.h"
#include <math.h>

void synth_sin(int32_t *out, int n, int fs, double f, double phase,
               int32_t amp)
{
    /* ------------------------------------------------------------------
     * TODO: 对照 00-A1-A5-start-plan.md §2 的公式，自己填这个循环。
     *
     * 需要：
     *   #include <math.h>     （sin / M_PI）
     *   编译已加 -lm，不用改 Makefile
     *
     * 提示（卡住 10 分钟再看计划文档「分步提示」）：
     *   1. 对每个采样点 i = 0 .. n-1 算一个值
     *   2. 公式在计划文档 §2「原理回顾」
     *   3. 最后转成 int32_t 写进 out[i]
     * ------------------------------------------------------------------ */
    (void)fs;
    (void)f;
    (void)phase;
    (void)amp;

    for (int i = 0; i < n; i++) 
    {
        
        out[i] = (int32_t)(amp * sin(2*M_PI * f / fs * i + phase));
    }
}
