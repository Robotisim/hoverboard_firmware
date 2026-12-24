#include <assert.h>
#include "pixhawk2wd.h"
int main(void) {
    assert(pwmWheelCommand(1000, 1000) == 250);
    assert(pwmWheelCommand(-1000, -1000) == -250);
    assert(pwmWheelCommand(1000, -1000) == 125);
    assert(pwmWheelCommand(-1000, 1000) == -125);
    assert(pwmWheelCommand(1000, 400) == 175);
    assert(pwmWheelCommand(400, 1000) == 100);
    assert(pwmWheelCommand(0, 1000) == 0);
    assert(pwmWheelCommand(32767, 32767) == 250);
    assert(pwmWheelCommand(-32768, -32768) == -250);
    for (int l = -1000; l <= 1000; ++l) {
        for (int r = -1000; r <= 1000; ++r) {
            int a = pwmWheelCommand(l, r), b = pwmWheelCommand(r, l);
            assert(a >= -250 && a <= 250 && a*l >= 0);
            assert(a == -pwmWheelCommand(-l, -r));
            assert(l != 0 || a == 0);
            int error = 8*(a-b) - (l-r);
            assert(error >= -14 && error <= 14);
        }
    }
    assert(!pwmReady(0,100,100,500,500));
    assert(!pwmReady(100,0,0,500,900));
    assert(!pwmReady(200,0,0,500,500));
    assert(!pwmReady(699,1,1,500,500));
    assert(pwmReady(700,0,0,500,500));
    assert(pwmReady(720,0,0,0,1000));
    assert(!pwmReady(820,0,100,0,1000));
    assert(!pwmReady(840,0,0,0,1000));
    assert(!pwmReady(860,0,0,500,500));
    assert(pwmReady(1360,0,0,500,500));
    assert(!pwmReady(1460,100,0,500,500));
}
