// Unit 0x005E70E0-0x005E7108 (.text): fn_005E70E0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// __aeabi_idivmod (0x002FE210), called for a / b and a % b.

#include "types.h"

// Signed division rounded up, as s16; 1 when the divisor is 0.
extern "C" s16 fn_005E70E0(int a, int b) {
    if (b == 0) {
        return 1;
    }
    s16 q = a / b;
    if (a % b != 0) {
        q++;
    }
    return q;
}
