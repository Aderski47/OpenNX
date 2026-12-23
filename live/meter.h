#ifndef OPENNX_METER_H
#define OPENNX_METER_H
#include <stdint.h>
#include <stddef.h>
/* Supply a complete, stable landscape luma plane, including row padding.
   Caller owns both buffers and must keep them disjoint. No hardware access. */
typedef struct {
    uint32_t hist[256], marked;
    uint16_t wave[64][180]; /* row zero is brightest, four columns per bin */
    uint8_t stripes[480][90]; /* MSB first, transparent where clear */
} nx_meter;
int nx_measure(nx_meter *out, const uint8_t *plane, size_t length, size_t stride,
               size_t left, unsigned black, unsigned white, unsigned percent);
#endif
