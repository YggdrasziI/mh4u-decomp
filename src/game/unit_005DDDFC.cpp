// Unit 0x005DDDFC-0x005DDE28 (.text): fn_005DDDFC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005DDDFC-0x005DDE28 (.text): fn_005DDDFC, written from the original assembly
// (2026-12-18). Names are not proven.

#include "types.h"

// A pointer to an object with a word table at 0x381C (read as such here only).
extern u8* lbl_01057298;

// Returns entry [arg0+0x18] of the word table at 0x381C of the object lbl_01057298
// points to, or 0 when that index is 0.
extern "C" u32 fn_005DDDFC(u8* arg0) {
    u32 idx = *(u32*)(arg0 + 0x18);
    if (idx != 0) {
        return *(u32*)(lbl_01057298 + idx * 4 + 0x381C);
    }
    return 0;
}
