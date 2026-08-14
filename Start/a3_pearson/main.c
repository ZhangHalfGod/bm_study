#include "assert_util.h"
#include "pearson.h"
#include "synth.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define FS   48000
#define FREQ 1000.0
#define N    4800
#define AMP  0x7FFFFF

int main(void)
{
    int32_t *x   = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    int32_t *y0  = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    int32_t *y45 = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    int32_t *y90 = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    int32_t *ypi = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    int32_t *z   = (int32_t *)calloc((size_t)N, sizeof(int32_t));
    if (!x || !y0 || !y45 || !y90 || !ypi || !z) {
        fprintf(stderr, "calloc failed\n");
        return 1;
    }

    synth_sin(x, N, FS, FREQ, 0.0, AMP);
    synth_sin(y0, N, FS, FREQ, 0.0, AMP);           /* 同相 */
    synth_sin(y45, N, FS, FREQ, M_PI / 4.0, AMP);   /* 45°，r ≈ 0.707 */
    synth_sin(y90, N, FS, FREQ, M_PI / 2.0, AMP);   /* 90°，r ≈ 0 */
    synth_sin(ypi, N, FS, FREQ, M_PI, AMP);         /* 反相 */
    /* z 保持全 0，测护栏 */

    double r0  = pearson(x, y0, N);
    double r45 = pearson(x, y45, N);
    double r90 = pearson(x, y90, N);
    double rpi = pearson(x, ypi, N);
    double rz  = pearson(x, z, N);

    printf("=== A3 pearson ===\n");
    printf("  info  same-phase  r = %.6f  (expect ~ +1)\n", r0);
    printf("  info  45-deg      r = %.6f  (expect ~ +0.707)\n", r45);
    printf("  info  90-deg      r = %.6f  (expect ~  0)\n", r90);
    printf("  info  opposite    r = %.6f  (expect ~ -1)\n", rpi);
    printf("  info  vs zeros    r = %.6f  (expect NAN)\n", rz);

    CHECK(r0 > 0.999, "same phase r > 0.999");
    CHECK_NEAR_F64(r45, 0.70710678, 0.01, "45 deg r ≈ 0.707");
    CHECK(fabs(r90) < 0.01, "90 deg |r| < 0.01");
    CHECK(rpi < -0.999, "opposite r < -0.999");
    CHECK(isnan(rz), "zero-variance guard => NAN");

    int rc = test_summary("A3");
    free(x);
    free(y0);
    free(y45);
    free(y90);
    free(ypi);
    free(z);
    return rc;
}
