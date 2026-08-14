#ifndef ASSERT_UTIL_H
#define ASSERT_UTIL_H

#include <math.h>
#include <stdio.h>
#include <stdint.h>

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(cond, msg)                                                       \
    do {                                                                       \
        if (cond) {                                                            \
            g_pass++;                                                          \
            printf("  PASS  %s\n", (msg));                                     \
        } else {                                                               \
            g_fail++;                                                          \
            printf("  FAIL  %s\n", (msg));                                     \
        }                                                                      \
    } while (0)

#define CHECK_NEAR_I32(actual, expected, tol, msg)                             \
    do {                                                                       \
        int64_t _a = (int64_t)(actual);                                        \
        int64_t _e = (int64_t)(expected);                                      \
        int64_t _d = _a > _e ? _a - _e : _e - _a;                              \
        CHECK(_d <= (int64_t)(tol), (msg));                                    \
    } while (0)

#define CHECK_NEAR_F64(actual, expected, tol, msg)                             \
    do {                                                                       \
        double _d = fabs((double)(actual) - (double)(expected));               \
        CHECK(_d <= (double)(tol), (msg));                                     \
    } while (0)

static inline int test_summary(const char *suite)
{
    printf("\n[%s] %d passed, %d failed\n", suite, g_pass, g_fail);
    return g_fail ? 1 : 0;
}

#endif /* ASSERT_UTIL_H */
