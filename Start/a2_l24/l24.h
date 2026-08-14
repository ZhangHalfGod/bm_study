#ifndef L24_H
#define L24_H

#include <stdint.h>

/*
 * L24：每样本 3 字节，大端 [b2 b1 b0]。
 * 这是 AES3 / 专业音频里常见的 24-bit PCM 打包方式。
 *
 * 两个函数都由你实现（计划文档 §3）。
 */

/* 把 24-bit 范围内的 int32 打成 3 字节大端。负值用二进制补码的低 24 位。 */
void l24_encode(int32_t sample, uint8_t bytes[3]);

/* 3 字节大端 → int32，必须做符号扩展。 */
int32_t l24_decode(const uint8_t bytes[3]);

#endif /* L24_H */
