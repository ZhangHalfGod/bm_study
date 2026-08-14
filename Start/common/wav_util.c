#include "wav_util.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

int dump_i32_bin(const char *path, const int32_t *x, int n)
{
    FILE *fp = fopen(path, "wb");
    if (!fp) {
        perror(path);
        return -1;
    }
    size_t nw = fwrite(x, sizeof(int32_t), (size_t)n, fp);
    fclose(fp);
    return (nw == (size_t)n) ? 0 : -1;
}

int dump_i32_txt(const char *path, const int32_t *x, int n)
{
    FILE *fp = fopen(path, "w");
    if (!fp) {
        perror(path);
        return -1;
    }
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d\n", x[i]);
    }
    fclose(fp);
    return 0;
}

int dump_stereo_txt(const char *path, const int32_t *ch1, const int32_t *ch2,
                    int n)
{
    FILE *fp = fopen(path, "w");
    if (!fp) {
        perror(path);
        return -1;
    }
    fprintf(fp, "index\tch1\tch2\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d\t%d\t%d\n", i, ch1[i], ch2[i]);
    }
    fclose(fp);
    return 0;
}

static void wr_u32le(FILE *fp, uint32_t v)
{
    unsigned char b[4] = {
        (unsigned char)(v & 0xFFu),
        (unsigned char)((v >> 8) & 0xFFu),
        (unsigned char)((v >> 16) & 0xFFu),
        (unsigned char)((v >> 24) & 0xFFu),
    };
    fwrite(b, 1, 4, fp);
}

static void wr_u16le(FILE *fp, uint16_t v)
{
    unsigned char b[2] = {
        (unsigned char)(v & 0xFFu),
        (unsigned char)((v >> 8) & 0xFFu),
    };
    fwrite(b, 1, 2, fp);
}

int dump_wav_i32_stereo(const char *path, const int32_t *ch1, const int32_t *ch2,
                        int n, int fs)
{
    const uint16_t channels = 2;
    const uint16_t bits = 32;
    const uint32_t byte_rate = (uint32_t)fs * channels * (bits / 8);
    const uint16_t block_align = channels * (bits / 8);
    const uint32_t data_bytes = (uint32_t)n * block_align;
    const uint32_t riff_size = 36u + data_bytes;

    FILE *fp = fopen(path, "wb");
    if (!fp) {
        perror(path);
        return -1;
    }

    fwrite("RIFF", 1, 4, fp);
    wr_u32le(fp, riff_size);
    fwrite("WAVE", 1, 4, fp);

    fwrite("fmt ", 1, 4, fp);
    wr_u32le(fp, 16);          /* PCM fmt chunk size */
    wr_u16le(fp, 1);           /* PCM */
    wr_u16le(fp, channels);
    wr_u32le(fp, (uint32_t)fs);
    wr_u32le(fp, byte_rate);
    wr_u16le(fp, block_align);
    wr_u16le(fp, bits);

    fwrite("data", 1, 4, fp);
    wr_u32le(fp, data_bytes);

    for (int i = 0; i < n; i++) {
        wr_u32le(fp, (uint32_t)ch1[i]);
        wr_u32le(fp, (uint32_t)ch2[i]);
    }

    fclose(fp);
    return 0;
}
