// Unit 0x005E6460-0x005E64B0 (.text): fn_005E6460, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E6460-0x005E64B0 (.text): fn_005E6460, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern u8* lbl_00FCF7EC;

extern "C" int fn_00C1DAF0(u8* obj, u8* sub);
extern "C" void fn_00C20590(u8* obj, u32 arg1, u8* sub, int arg3);
extern "C" void fn_00C26030(u8* obj, u8* sub, u32 arg2);

extern "C" void fn_005E6460(void* self, u32 arg1, int flag) {
    if (flag != 0) {
        int r = fn_00C1DAF0(lbl_00FCF7EC, lbl_00FCF7EC + 0x5C);
        fn_00C20590(lbl_00FCF7EC, arg1, lbl_00FCF7EC + 0x1BA, r);
    } else {
        fn_00C26030(lbl_00FCF7EC, lbl_00FCF7EC + 0x5C, arg1);
    }
}
