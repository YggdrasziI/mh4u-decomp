// Unit 0x005EDC78-0x005EDC88 (.text): fn_005EDC78, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005EDC78-0x005EDC88 (.text): fn_005EDC78, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern "C" void fn_00624830(void);
extern "C" void fn_005EDC88(void);

// Calls fn_00624830, then tail-calls fn_005EDC88.
extern "C" void fn_005EDC78(void) {
    fn_00624830();
    fn_005EDC88();
}
