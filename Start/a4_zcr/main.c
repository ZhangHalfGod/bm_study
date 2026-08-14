#include "assert_util.h"
#include "synth.h"
#include "zcr.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define FS   48000
#define N    4800
#define AMP  0x7FFFFF

int main(void)
{
    int32_t *x1k  = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    int32_t *x440 = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    int32_t *z    = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    if (!x1k || !x440 || !z) {
        fprintf(stderr, "calloc failed\n");
        return 1;
    }

    synth_sin(x1k, N, FS, 1000.0, 0.0, AMP);
    synth_sin(x440, N, FS, 440.0, 0.0, AMP);
    /* z 全 0 */

    double f1k = 0.0, f440 = 0.0, fz = 0.0;
    int rc1k  = zcr_freq(x1k, N, FS, &f1k);
    int rc440 = zcr_freq(x440, N, FS, &f440);
    int rcz   = zcr_freq(z, N, FS, &fz);

    printf("=== A4 zero-crossing frequency ===\n");
    printf("  info  1kHz  rc=%d  f=%.2f Hz  (expect 990~1010)\n", rc1k, f1k);
    printf("  info  440Hz rc=%d  f=%.2f Hz  (expect ~440)\n", rc440, f440);
    printf("  info  zeros rc=%d  f=%.2f Hz  (expect TOO_FEW)\n", rcz, fz);

    CHECK(rc1k == ZCR_OK, "1kHz returns ZCR_OK");
    CHECK(f1k >= 990.0 && f1k <= 1010.0, "1kHz estimate in [990, 1010]");
    CHECK(rc440 == ZCR_OK, "440Hz returns ZCR_OK");
    CHECK(f440 >= 430.0 && f440 <= 450.0, "440Hz estimate in [430, 450]");
    CHECK(rcz == ZCR_ERR_TOO_FEW, "silence => ZCR_ERR_TOO_FEW");

    int rc = test_summary("A4");
    free(x1k);
    free(x440);
    free(z);
    return rc;
}
