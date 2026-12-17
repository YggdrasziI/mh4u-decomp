// Unit 0x00CF517C-0x00CF5250 (.text): fn_00CF517C, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

// A pointer to an object whose u16 at 0x4E is a count (role unknown).
extern u8* lbl_0107EC0C;

// Looks up two ids in the u8 table at 0x84 of self; stores whether the first comes
// before the second, and the words at 0x90 and 0x94 (roles unknown).
extern "C" u32 fn_00CF517C(u8* self, u32 id0, u32 id1, u8* outOrder, u32* out90, u32* out94) {
    if (*(u32*)(self + 0x90) == 0) {
        return 0xE0A14827;
    }
    u32 err = 0xE0E14826;
    if (id0 == 0xFD || id1 == 0xFD) {
        return err;
    }
    if ((u32)((u32)outOrder - 0x100000) >= 0x3FF00000) {
        return err;
    }
    // idx1 declared before idx0 gives the original register choice.
    u32 idx1;
    u32 idx0;
    idx1 = idx0 = 12;
    s32 count = *(u16*)(lbl_0107EC0C + 0x4E);
    for (s32 i = 0; i < count; i++) {
        u32 c = self[0x84 + i];
        if (c == id0) idx0 = i;
        if (c == id1) idx1 = i;
    }
    if (idx0 == 12 && idx1 == 12) {
        return err;
    }
    *outOrder = idx0 < idx1;
    *out90 = *(u32*)(self + 0x90);
    *out94 = *(u32*)(self + 0x94);
    return 0;
}
