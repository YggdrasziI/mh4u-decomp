// Unit 0x005E69F8-0x005E6A6C (.text): fn_005E69F8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E69F8-0x005E6A6C (.text): fn_005E69F8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern u8* lbl_00FCF7EC;

extern "C" int fn_00C26030(u8* obj, u8* arg1, int arg2);
extern "C" int fn_00C1DAF0(u8* obj, u8* arg1);
extern "C" int fn_00C20590(u8* obj, int arg1, u8* arg2, int arg3);

extern "C" int fn_005E69F8(void* self, int arg1) {
    int a = fn_00C26030(lbl_00FCF7EC, lbl_00FCF7EC + 0x5C, arg1);
    int b = fn_00C1DAF0(lbl_00FCF7EC, lbl_00FCF7EC + 0x5C);
    int c = fn_00C20590(lbl_00FCF7EC, arg1, lbl_00FCF7EC + 0x1BA, b);
    if (a < 0) {
        if (c < 0) {
            return -1;
        }
        return c;
    }
    if (a <= 0) {
        return c;
    }
    if (c <= 0) {
        return a;
    }
    return c + a;
}
