#ifndef SYNTH_H
#define SYNTH_H

#include <stdint.h>

/*
 * 生成 n 点正弦波，写入 out[0 .. n-1]。
 *
 *   fs    : 采样率 (Hz)，例如 48000
 *   f     : 频率 (Hz)，例如 1000
 *   phase : 初相位 (弧度)，0 / π/2 / π 给 A3 复用
 *   amp   : 峰值幅度，int32，建议 0x7FFFFF（给 A2 L24 铺路）
 *
 * 这是你要自己实现的函数。签名先定好，A3/A4/A5 都会调用它。
 */
void synth_sin(int32_t *out, int n, int fs, double f, double phase,
               int32_t amp);

#endif /* SYNTH_H */
