// Unit 0x005E7A24-0x005E7B40 (.text): fn_005E7A24, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E7A24-0x005E7B40 (.text): fn_005E7A24, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkOwner {
    u8 pad0[0xE30];
    u8* unkE30;
};

struct UnkObj {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 pad8;
    u8 unk9;
    u8 padA;
    u8 unkB;
    u8 padC[0x12 - 0xC];
    u8 unk12;
    u8 pad13[0x16 - 0x13];
    u16 unk16;
    u8 pad18[0x21 - 0x18];
    u8 unk21;
    u8 unk22;
    u8 pad23[0x1D0 - 0x23];
    UnkOwner* unk1D0;
    u8* unk1D4;
    u8* unk1D8;
    u8 pad1DC[0x32A - 0x1DC];
    u8 unk32A;
    u8 unk32B;
    u8 pad32C[0x334 - 0x32C];
    u8 unk334;
    u8 pad335[0x344 - 0x335];
    u8 unk344;
    u8 pad345[0x45C - 0x345];
    u8 unk45C;
};

extern void* lbl_00EDBE90;
extern void* lbl_00FCCD6C;
extern u8* lbl_00FCF7EC;

extern "C" int fn_009BF758(void*);
extern "C" int fn_009E0C88(void*);
extern "C" u8* fn_00C1EF7C(u8*, u8*, int);
extern "C" void fn_0060CD50(UnkObj*);
extern "C" void fn_0031294C(void*, int);
extern "C" void fn_0028F440(void);

static inline void setPtrs(UnkObj* self, u8* p) {
    self->unk1D8 = p;
    self->unk1D4 = p + 0x20;
}

extern "C" void fn_005E7A24(UnkObj* self, int arg1) {
    UnkOwner* owner = self->unk1D0;
    switch (self->unk5) {
    case 2:
        if (fn_009BF758(lbl_00EDBE90) != 0) {
            return;
        }
        if (fn_009E0C88(lbl_00EDBE90) == 7) {
            return;
        }
    case 1:
        break;
    default:
        return;
    }
    self->unk6 = 1;
    if (self->unk5 == 2) {
        setPtrs(self, fn_00C1EF7C(lbl_00FCF7EC, lbl_00FCF7EC + 0x5C, 1));
    } else {
        setPtrs(self, owner->unkE30 + 0x236);
    }
    self->unk4 = 1;
    self->unk7 = 0;
    self->unk32A = 0;
    self->unk0 = 0;
    self->unk1 = 0;
    self->unk2 = 0;
    self->unk12 = 0;
    self->unk16 = 0;
    self->unkB = 0;
    self->unk32B = 4;
    fn_0060CD50(self);
    self->unk9 = 10;
    self->unk21 = 0;
    self->unk344 = 0;
    self->unk334 = 0;
    self->unk22 = 0;
    self->unk45C = 1;
    if (arg1 != 0) {
        fn_0031294C(lbl_00FCCD6C, 6);
    }
    fn_0028F440();
}
