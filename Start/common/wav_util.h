#ifndef WAV_UTIL_H
#define WAV_UTIL_H

#include <stdint.h>

/* Dump n samples of int32 as little-endian raw PCM. */
int dump_i32_bin(const char *path, const int32_t *x, int n);

/* Dump n samples as one integer per line (easy for Python / Excel). */
int dump_i32_txt(const char *path, const int32_t *x, int n);

/* Dump stereo as: index  ch1  ch2 */
int dump_stereo_txt(const char *path, const int32_t *ch1, const int32_t *ch2,
                    int n);

/* 32-bit PCM WAV, stereo, little-endian. */
int dump_wav_i32_stereo(const char *path, const int32_t *ch1, const int32_t *ch2,
                        int n, int fs);

#endif /* WAV_UTIL_H */
