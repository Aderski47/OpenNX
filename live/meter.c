#include "meter.h"
#include <string.h>
int nx_measure(nx_meter *out, const uint8_t *plane, size_t length, size_t stride,
               size_t left, unsigned black, unsigned white, unsigned percent) {
    if (!out) return -1;
    memset(out, 0, sizeof *out);
    if (!plane || black >= white || white > 255 || !percent || percent > 100 ||
        stride < 720 || left > stride - 720 || length / stride < 480) return -1;
    unsigned limit = black + ((white - black) * percent + 99) / 100;
    for (unsigned y=0; y<480; ++y) {
        const uint8_t *row = plane + y*stride + left;
        for (unsigned x=0; x<720; ++x) {
            unsigned v = row[x];
            ++out->hist[v];
            ++out->wave[63-(v>>2)][x>>2];
            if (v >= limit) {
                ++out->marked;
                if (((x+y)&7)<4) out->stripes[y][x>>3] |= 128u>>(x&7);
            }
        }
    }
    return 0;
}
