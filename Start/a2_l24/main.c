#include "assert_util.h"
#include "l24.h"

#include <stdint.h>
#include <stdio.h>

/* 算术右移符号扩展，用来对照你的 l24_decode，不是你要交的实现。 */
static int32_t sign_extend_shift(uint32_t u24)
{
    return (int32_t)(u24 << 8) >> 8;
}

static uint32_t pack_be24(const uint8_t b[3])
{
    return ((uint32_t)b[0] << 16) | ((uint32_t)b[1] << 8) | (uint32_t)b[2];
}

static void check_pair(const char *name, const uint8_t b[3], int32_t expect)
{
    int32_t got = l24_decode(b);
    uint32_t u24 = pack_be24(b);
    int32_t via_shift = sign_extend_shift(u24);

    printf("  info  %s  bytes=%02X %02X %02X  decode=%d  expect=%d  shift=%d\n",
           name, b[0], b[1], b[2], got, expect, via_shift);
    CHECK(got == expect, name);
    CHECK(got == via_shift, "matches (v<<8)>>8");
}

static void check_roundtrip(int32_t sample, const char *name)
{
    uint8_t b[3];
    l24_encode(sample, b);
    int32_t back = l24_decode(b);
    printf("  info  encode %s  %d -> %02X %02X %02X -> %d\n",
           name, sample, b[0], b[1], b[2], back);
    CHECK(back == sample, name);
}

int main(void)
{
    const uint8_t z[]     = {0x00, 0x00, 0x00};
    const uint8_t maxp[]  = {0x7F, 0xFF, 0xFF}; /*  8388607 */
    const uint8_t minn[]  = {0x80, 0x00, 0x00}; /* -8388608 */
    const uint8_t neg1[]  = {0xFF, 0xFF, 0xFF}; /* -1 */

    printf("=== A2 L24 decode (known bytes) ===\n");
    check_pair("0x000000 -> 0", z, 0);
    check_pair("0x7FFFFF -> 8388607", maxp, 8388607);
    check_pair("0x800000 -> -8388608", minn, -8388608);
    check_pair("0xFFFFFF -> -1", neg1, -1);

    printf("\n=== A2 L24 encode/decode roundtrip ===\n");
    check_roundtrip(0, "roundtrip 0");
    check_roundtrip(8388607, "roundtrip +max");
    check_roundtrip(-8388608, "roundtrip -max");
    check_roundtrip(-1, "roundtrip -1");
    check_roundtrip(0x400000, "roundtrip 0x400000"); /* A1 幅度附近 */

    return test_summary("A2");
}
