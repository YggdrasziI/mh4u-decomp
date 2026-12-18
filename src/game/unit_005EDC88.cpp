// Unit 0x005EDC88-0x005EDCBC (.text): fn_005EDC88, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005EDC88-0x005EDCBC (.text): fn_005EDC88, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkCounter {
    u32 unk0;
    s32 unk4;
    u32 unk8;
};

extern UnkCounter lbl_00EECEC8;
extern u8 lbl_0108F9F0[0x40];

extern "C" void fn_0059198C(void* p);

// Calls fn_0059198C when the counter at 0x4 is 1, then decrements it if positive.
extern "C" void fn_005EDC88(void) {
    if (lbl_00EECEC8.unk4 == 1) {
        fn_0059198C(lbl_0108F9F0);
    }
    if (lbl_00EECEC8.unk4 > 0) {
        lbl_00EECEC8.unk4--;
    }
}
