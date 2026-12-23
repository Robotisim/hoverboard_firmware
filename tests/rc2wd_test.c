#include <assert.h>
#include "rc2wd.h"

static RcGuard g;
static int16_t x, y;
static bool frame(uint32_t t, int steering, int speed, int sw) {
    uint8_t b[28] = {steering, steering >> 8, speed, speed >> 8,
                     0, 0, 0, 0, sw, sw >> 8};
    return rcDrive(&g, t, t, b, &x, &y);
}
static void ready(void) {
    for (unsigned t = 100; t <= 600; t += 10)
        assert(!frame(t, 1500, 1500, 1000));
}
int main(void) {
    assert(!frame(0, 1500, 1500, 2000));
    ready();
    assert(!frame(610, 1500, 2000, 2000));
    assert(!frame(620, 1500, 1500, 2000));
    ready();
    assert(frame(610, 1500, 1500, 2000));
    assert(frame(620, 1000, 2000, 2000) && x == -1000 && y == 1000);
    uint8_t held[28] = {220,5,208,7,0,0,0,0,208,7};
    assert(!rcDrive(&g,720,620,held,&x,&y) && !x && !y);
    assert(!frame(730, 1500, 1500, 2000));
    ready();
    assert(frame(610, 1500, 1500, 2000));
    assert(!frame(620, 1500, 1500, 1500));
    assert(!frame(630, 1500, 1500, 2000));
    ready();
    assert(frame(610, 1500, 1500, 2000));
    assert(!frame(620, 1500, 0, 2000));
    ready();
    assert(frame(610, 1500, 1500, 2000));
    assert(!frame(620, 1500, 2000, 1000));
    assert(rcLimit(1000)==50 && rcLimit(-1000)==-50 && rcLimit(0)==0);
}
