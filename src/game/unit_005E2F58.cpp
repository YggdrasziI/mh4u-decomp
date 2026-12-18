// Unit 0x005E2F58-0x005E3090 (.text): fn_005E2F58, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E2F58-0x005E3090 (.text): fn_005E2F58, written from the original assembly
// (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Four words at 0x12C of the object (left, top, right, bottom by their use here).
struct UnkRect {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    UnkRect(s32 a, s32 b, s32 c, s32 d) : x0(a), y0(b), x1(c), y1(d) {}
};

extern "C" void fn_005E2974(u8* self, UnkRect* rect);
extern "C" void fn_005E4C0C(u8* self, u32 arg1, u32 arg2, u32 arg3, float arg4);

extern "C" void fn_005E2F58(u8* self, u32 arg1, u32 arg2, u32 arg3, float arg4) {
    u32 size = *(u32*)(self + 0x14C);
    s32 x0 = *(s32*)(self + 0x12C);
    s32 y0 = *(s32*)(self + 0x130);
    s32 x1 = *(s32*)(self + 0x134);
    s32 y1 = *(s32*)(self + 0x138);
    s32 w = (u16)size;
    s32 h = size >> 16;

    if (y0 > 0) {
        UnkRect r(0, 0, w, y0);
        fn_005E2974(self, &r);
        fn_005E4C0C(self, arg1, arg2, arg3, arg4);
    }
    if (y1 < h) {
        UnkRect r(0, y1, w, h);
        fn_005E2974(self, &r);
        fn_005E4C0C(self, arg1, arg2, arg3, arg4);
    }
    if (x0 > 0) {
        UnkRect r(0, 0, x0, h);
        fn_005E2974(self, &r);
        fn_005E4C0C(self, arg1, arg2, arg3, arg4);
    }
    if (x1 < w) {
        UnkRect r(x1, 0, w, h);
        fn_005E2974(self, &r);
        fn_005E4C0C(self, arg1, arg2, arg3, arg4);
    }
}
