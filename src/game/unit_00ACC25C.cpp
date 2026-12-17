// Unit 0x00ACC25C-0x00ACC3C0 (.text): fn_00ACC25C, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

// Pointer to an object; a u16 table lives at 0x5C + 0xC698 in it.
extern u8* lbl_00FCF7EC;

union UnkIds {
    u32 w[7];
    u8 v[28];
};

// Flag numbers, ended by 0xFF.
extern const UnkIds lbl_00DF760C;

struct UnkFlags {
    u8 pad[0xC698];
    u16 flags[256];
};

// Returns 0 when one of the required flags is clear, 1 otherwise.
extern "C" int fn_00ACC25C() {
    UnkIds ids = lbl_00DF760C;
    UnkFlags* f = (UnkFlags*)(lbl_00FCF7EC + 0x5C);
    u8 i = 0;
    for (;;) {
        if (ids.v[i] == 0xFF) {
            break;
        }
        if (f->flags[ids.v[i]] == 0) {
            return 0;
        }
        i++;
    }
    if (f->flags[11] == 0 && f->flags[121] == 0) {
        return 0;
    }
    if (f->flags[48] == 0 && f->flags[114] == 0) {
        return 0;
    }
    if (f->flags[40] == 0 && f->flags[115] == 0) {
        return 0;
    }
    if (f->flags[44] == 0 && f->flags[98] == 0) {
        return 0;
    }
    if (f->flags[28] == 0 && f->flags[97] == 0) {
        return 0;
    }
    if (f->flags[19] == 0 && f->flags[112] == 0 && f->flags[45] == 0) {
        return 0;
    }
    if (f->flags[42] == 0 && f->flags[113] == 0 && f->flags[43] == 0) {
        return 0;
    }
    return 1;
}
