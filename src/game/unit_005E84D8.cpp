// Unit 0x005E84D8-0x005E84F0 (.text): fn_005E84D8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E84D8-0x005E84F0 (.text): fn_005E84D8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern "C" int fn_005F06D0(void* a0, u32 a1, u32 a2, u32 a3, u32 a4);

// Forwards its four arguments to fn_005F06D0 with 0xFFFF as fifth argument.
extern "C" int fn_005E84D8(void* a0, u32 a1, u32 a2, u32 a3) {
    return fn_005F06D0(a0, a1, a2, a3, 0xFFFF);
}
