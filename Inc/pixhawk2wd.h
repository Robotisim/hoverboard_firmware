#pragma once
#include <stdint.h>
#include <stdbool.h>

// Ages in ms, widths in microseconds minus 1000.
static inline bool pwmReady(uint32_t now, uint32_t age1, uint32_t age2,
                            uint16_t left, uint16_t right) {
    static bool ready, timing;
    static uint32_t since;
    if (age1 >= 100 || age2 >= 100) {
        ready = timing = false;
    } else if (!ready) {
        if (left < 470 || left > 530 || right < 470 || right > 530) {
            timing = false;
        } else if (!timing) {
            timing = true;
            since = now;
        } else if (now - since >= 500) {
            ready = true;
        }
    }
    return ready;
}

// Keep 25% of the shared drive and 12.5% of the differential.
// Reduce the faster wheel only on arcs so a stopped wheel stays stopped.
static inline int16_t pwmWheelCommand(int16_t wheel, int16_t other) {
    int32_t w = wheel > 1000 ? 1000 : wheel < -1000 ? -1000 : wheel;
    int32_t shared = 0;
    if (w > 0 && other > 0) shared = other < w ? other : w;
    if (w < 0 && other < 0) shared = other > w ? other : w;
    return (w + shared) / 8;
}
