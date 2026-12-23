#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t last, since;
    enum { LOCKED, CENTERING, READY, DRIVING } state;
} RcGuard;

static inline uint16_t rcChannel(const uint8_t *bytes, unsigned channel) {
    unsigned i = 2 * (channel - 1);
    return bytes[i] | ((uint16_t)bytes[i+1] << 8);
}

// Called with a coherent copy of the most recent checksum-valid iBUS frame.
static inline bool rcDrive(RcGuard *g, uint32_t now, uint32_t stamp,
                           const uint8_t *bytes, int16_t *turn, int16_t *drive) {
    *turn = *drive = 0;
    int x = rcChannel(bytes, 1) - 1500;
    int y = rcChannel(bytes, 2) - 1500;
    int sw = rcChannel(bytes, 5);
    if (stamp - g->last >= 100) g->state = LOCKED;
    g->last = stamp;
    if (now - stamp >= 100 || x < -550 || x > 550 || y < -550 || y > 550 ||
        sw < 950 || sw > 2050 || (sw > 1200 && sw < 1800)) {
        g->state = LOCKED;
        return false;
    }
    bool centered = x >= -40 && x <= 40 && y >= -40 && y <= 40;
    if (sw <= 1200) {
        if (!centered) g->state = LOCKED;
        else if (g->state == LOCKED || g->state == DRIVING) {
            g->since = stamp;
            g->state = CENTERING;
        } else if (stamp - g->since >= 500) g->state = READY;
        return false;
    }
    if (g->state != DRIVING) {
        g->state = (g->state == READY && centered) ? DRIVING : LOCKED;
    }
    if (g->state != DRIVING) return false;
    *turn = x * 2;
    *drive = y * 2;
    return true;
}

static inline int16_t rcLimit(int16_t mixed) {
    return mixed / 20; // Mixer clamps each wheel to +/-1000 before scaling.
}
