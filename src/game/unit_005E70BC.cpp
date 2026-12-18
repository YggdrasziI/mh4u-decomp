// Unit 0x005E70BC-0x005E70E0 (.text): fn_005E70BC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E70BC-0x005E70E0 (.text): fn_005E70BC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern "C" int fn_005ED674(void* self, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6);

// Forwards its five arguments to fn_005ED674 with 4 and 0 added.
extern "C" int fn_005E70BC(void* self, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    return fn_005ED674(self, arg1, arg2, arg3, arg4, 4, 0);
}
