// Unit 0x005EDED4-0x005EE078 (.text): fn_005EDED4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 97.33 % (two nops before bl fn_00B85B28 missing; mask in r0 instead of r4).

// Unit 0x005EDED4-0x005EE078 (.text): fn_005EDED4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkLog {
    u8 unk00[2];
    u8 unk02;
    u8 unk03;
};

struct UnkSelf {
    u8 unk00[5];
    u8 unk05;
    u8 unk06[3];
    u8 unk09;
    u8 unk0A[0x21 - 0xA];
    u8 unk21;
    u8 unk22[0x1D0 - 0x22];
    u32 unk1D0;
};

extern u8* lbl_00FB6B7C;
extern void* lbl_00FB8328;
extern void* lbl_00FBEFFC;
extern void* lbl_00FCCD6C;
extern UnkLog lbl_0108BFB4;

extern "C" void* fn_006963F8(void*);
extern "C" int fn_00986E74(void*);
extern "C" void fn_009897AC(void*);
extern "C" int fn_00B85B28(int);
extern "C" void fn_006A9F70(void*, u32);
extern "C" u8 fn_002B02FC(void* obj, u32 id);
extern "C" int fn_00B84F38(int);
extern "C" void fn_00B8975C(void);
extern "C" void fn_0031294C(void* obj, u32 arg);
extern "C" int fn_002B5AC8(void*);
extern "C" int fn_002B1040(void*);

extern "C" int fn_005EDED4(UnkSelf* self, u32 buttons) {
    if (self->unk21 == 1 || self->unk09 != 0) {
        return 1;
    }
    if (self->unk05 == 1) {
        if (buttons & 0x4000) {
            void* obj = fn_006963F8(lbl_00FB8328);
            if (obj != 0 && fn_00986E74(obj) != 0) {
                fn_009897AC(obj);
                return 4;
            }
            if (fn_00B85B28((s8)lbl_00FB6B7C[0x2F]) != 0) {
                fn_006A9F70(lbl_00FBEFFC, self->unk1D0);
                return 4;
            }
        }
        if (buttons & 0x80) {
            u8* p = lbl_00FB6B7C;
            u8 v = *(u32*)(p + 0xC8C);
            if (v != 6 && v != 0xE && v != 0x15) {
                if (fn_002B02FC(p, 0xD) != 1 || fn_00B84F38(6) != 0) {
                    fn_00B8975C();
                    fn_0031294C(lbl_00FCCD6C, 0x1A);
                    return 4;
                }
            }
        }
    }
    u8* p = lbl_00FB6B7C;
    if (fn_002B5AC8(p) && fn_002B1040(p)) {
        u32 mask = 0;
        u8 mode = lbl_00FB6B7C[0x2B];
        if (mode == 1) {
            mask = 0x200;
        } else if (mode == 2) {
            mask = 0x80;
        }
        if (buttons & mask) {
            lbl_0108BFB4.unk02 = 1;
            lbl_0108BFB4.unk03 = 1;
        }
    }
    return 0;
}
