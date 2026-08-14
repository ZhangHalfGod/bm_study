#include "l24.h"

void l24_encode(int32_t sample, uint8_t bytes[3])
{
    /* TODO: 把 sample 的低 24 位拆成大端 3 字节，写入 bytes[0..2]。
     * bytes[0] 是最高字节（b2），bytes[2] 是最低字节（b0）。
     * 提示：移位和 0xFF 掩码。 
    */
    uint32_t sample24 = (uint32_t)sample & 0xFFFFFF;
    bytes[0] = (uint8_t)(sample24 >> 16);
    bytes[1] = (uint8_t)(sample24 >> 8);
    bytes[2] = (uint8_t)(sample24);

}

int32_t l24_decode(const uint8_t bytes[3])
{
    /* TODO: 对照计划文档 §3「原理回顾」
    * 1. 三字节拼成一个整数（大端）
    * 2. 若超过 0x7FFFFF，做符号扩展
    * 也可对照：(int32_t)(v << 8) >> 8  结果应一致 
    */
    int32_t sample = ((int32_t) bytes[0]<<16 | (int32_t) bytes[1]<<8 | (int32_t) bytes[2]);
    sample > 0x7FFFFF ? sample-=0x1000000 : sample;
    
    return sample;

}
