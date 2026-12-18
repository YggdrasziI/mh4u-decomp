// Unit 0x005E84A0-0x005E84D8 (.text): fn_005E84A0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E84A0-0x005E84D8 (.text): fn_005E84A0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Matches at -O2 only: at -O3 armcc merges the two stack stores into an stmia.
#pragma O2

#include "types.h"

extern "C" int fn_005F06D0(s32* value, u32 a1, u32 a2, u32 a3, u32 a4);

// Widens a signed byte to a word, passes its address to fn_005F06D0 with 0xFFFF
// as the fifth argument, stores the updated word back as a byte and returns the
// callee's result.
extern "C" int fn_005E84A0(s8* value, u32 a1, u32 a2, u32 a3) {
    s32 tmp = *value;
    s32* p = &tmp;
    int ret = fn_005F06D0(p, a1, a2, a3, 0xFFFF);
    *value = tmp;
    return ret;
}
