#include "assert_util.h"
#include "synth.h"
#include "wav_util.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define FS         48000
#define FREQ       1000.0
#define DURATION   0.1
#define N          ((int)(FS * DURATION)) /* 4800 */
#define AMP        0x7FFFFF               /* 8388607，24-bit 满幅，给 A2 铺路 */
#define PERIOD     (FS / 1000)            /* 48 samples / cycle @ 1 kHz */

static int count_neg_zero_cross(const int32_t *x, int n)
{
    int c = 0;
    for (int i = 1; i < n; i++) {
        if (x[i - 1] >= 0 && x[i] < 0) {
            c++;
        }
    }
    return c;
}

static int32_t peak_abs(const int32_t *x, int n)
{
    int32_t p = 0;
    for (int i = 0; i < n; i++) {
        int32_t a = x[i] < 0 ? -x[i] : x[i];
        if (a > p) {
            p = a;
        }
    }
    return p;
}

int main(void)
{
    int32_t *ch1 = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    int32_t *ch2 = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    if (!ch1 || !ch2) {
        fprintf(stderr, "calloc failed\n");
        return 1;
    }

    /* 声道1：同相；声道2：反相（A3 会用到 phase 参数） */
    synth_sin(ch1, N, FS, FREQ, 0.0, AMP);
    synth_sin(ch2, N, FS, FREQ, 3.14159265358979323846, AMP);

    printf("=== A1 synth dump ===\n");
    printf("N=%d  fs=%d  f=%.1f  amp=%d (0x%X)\n", N, FS, (double)FREQ, AMP, AMP);

    if (dump_i32_bin("ch1.bin", ch1, N) != 0 ||
        dump_stereo_txt("stereo.txt", ch1, ch2, N) != 0 ||
        dump_wav_i32_stereo("stereo.wav", ch1, ch2, N, FS) != 0) {
        fprintf(stderr, "dump failed\n");
        free(ch1);
        free(ch2);
        return 1;
    }
    printf("wrote ch1.bin  stereo.txt  stereo.wav\n\n");

    printf("=== A1 acceptance ===\n");

    CHECK(N == 4800, "0.1s @ 48kHz => 4800 samples");

    {
        FILE *fp = fopen("ch1.bin", "rb");
        CHECK(fp != NULL, "ch1.bin exists");
        if (fp) {
            fseek(fp, 0, SEEK_END);
            long sz = ftell(fp);
            fclose(fp);
            CHECK(sz == (long)N * 4, "ch1.bin is 4800 * 4 bytes");
        }
    }

    /* 相位 0：四分之一周期处应接近 +amp / -amp */
    CHECK_NEAR_I32(ch1[0], 0, 2, "ch1[0] ~= 0 (sin(0))");
    CHECK_NEAR_I32(ch1[PERIOD / 4], AMP, 8, "ch1[12] ~= +amp (sin(pi/2))");
    CHECK_NEAR_I32(ch1[PERIOD / 2], 0, 8, "ch1[24] ~= 0 (sin(pi))");
    CHECK_NEAR_I32(ch1[3 * PERIOD / 4], -AMP, 8, "ch1[36] ~= -amp (sin(3pi/2))");

    /* 峰值应贴着 amp，不能全是 0 */
    CHECK_NEAR_I32(peak_abs(ch1, N), AMP, 8, "peak(|ch1|) ~= amp");

    /* 0.1s 应有 100 个完整周期 → 约 100 次负向过零 → 1000 Hz */
    {
        int zc = count_neg_zero_cross(ch1, N);
        double f_est = (double)zc / DURATION;
        printf("  info  neg-ZC=%d  f_est=%.1f Hz\n", zc, f_est);
        CHECK(f_est >= 990.0 && f_est <= 1010.0, "estimated f in [990, 1010] Hz");
    }

    /* 反相：ch2 ≈ -ch1（抽样几个点即可） */
    CHECK_NEAR_I32(ch2[PERIOD / 4], -ch1[PERIOD / 4], 8, "phase=pi => ch2[12] ~= -ch1[12]");

    int rc = test_summary("A1");
    free(ch1);
    free(ch2);
    return rc;
}
