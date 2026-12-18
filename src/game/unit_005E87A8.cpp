// Unit 0x005E87A8-0x005E87B4 (.text): fn_005E87A8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E87A8-0x005E87B4 (.text): fn_005E87A8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Takes two arguments (r0 and r1 are both read).
extern "C" void fn_005E87B4(int a, int b);

// Calls fn_005E87B4 with 4 for both arguments (tail call).
extern "C" void fn_005E87A8(void) {
    fn_005E87B4(4, 4);
}
