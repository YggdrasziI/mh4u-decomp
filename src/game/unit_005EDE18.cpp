// Unit 0x005EDE18-0x005EDED4 (.text): fn_005EDE18, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005EDE18-0x005EDED4 (.text): fn_005EDE18, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// -O2 for this unit: at -O3 the final load of unk04 is scheduled before the
// byte store (r1 for the zero); the original keeps the store first, in r0.
#pragma O2

struct UnkInner {
    u8 unk00[0x18];
    u32 unk18;
};

struct UnkHolder {
    u8 unk00[8];
    UnkInner* unk08;
};

struct UnkObj {
    void* unk00;
    void* unk04;
    u8 unk08[0x54 - 0x08];
    UnkHolder* unk54;
    u8 unk58[0x74 - 0x58];
    UnkHolder* unk74;
};

struct UnkState {
    u8 unk00;
    u8 unk01;
    u8 unk02[2];
    u32 unk04;
};

extern UnkState lbl_00EECEC8;
extern UnkObj lbl_0108F9F0;
extern u32 lbl_0104DF90;

extern "C" void fn_00591894(void*);
extern "C" void fn_00AE53E0(void*, int);
extern "C" void fn_00AE63C8(void*, int, int);
extern "C" void fn_005A9164(void*, int, int);

extern "C" void fn_005EDE18(void) {
    UnkState* st = &lbl_00EECEC8;
    if (st->unk04 == 0) {
        fn_00591894(&lbl_0108F9F0);
        UnkObj* obj = &lbl_0108F9F0;
        fn_00AE53E0(obj->unk00, 0);
        fn_00AE53E0(obj->unk04, 0);
        fn_00AE63C8(obj->unk00, 1, 0x2A);
        fn_00AE63C8(obj->unk04, 1, 0x2A);
        u32 v = lbl_0104DF90;
        obj->unk54->unk08->unk18 = v;
        obj->unk74->unk08->unk18 = v;
        fn_005A9164(obj->unk08, 0, 0x5A);
        fn_005A9164(obj->unk08 + 0x28, 0, 0x5A);
    }
    st->unk01 = 0;
    st->unk04++;
}
