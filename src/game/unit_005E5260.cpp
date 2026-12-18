// Unit 0x005E5260-0x005E52D0 (.text): fn_005E5260, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E5260-0x005E52D0 (.text): fn_005E5260, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkPair {
    u32 unk00;
    u32 unk04;
};

struct UnkObj {
    u8 unk00[0x10];
    UnkPair* unk10;  // 0x10
    u8 unk14[0x38 - 0x14];
    u32 unk38;       // 0x38
    u8 unk3C[0x4C - 0x3C];
    u32 unk4C;       // 0x4C
    u32 unk50;       // 0x50
    u8 unk54[0x1BC - 0x54];
    u32 unk1BC_0 : 8;
    u32 unk1BC_8 : 8;
    u32 unk1BC_16 : 16;
    u8 unk1C0[0x1E0 - 0x1C0];
    u32 unk1E0 : 12;
    u32 unk1E0_12 : 20;
};

extern "C" int fn_005E5414(UnkObj* self, u32 arg1, u32 arg2);

// The byte at bits 8-15 of 0x1BC, 0xFF read as 0. As an inline helper, the key load
// is scheduled before the load of 0x1BC as in the original (a ternary gives 85.54 %).
static inline u32 GetIndex(UnkObj* self) {
    if (self->unk1BC_8 == 0xFF) {
        return 0;
    }
    return self->unk1BC_8;
}

extern "C" int fn_005E5260(UnkObj* self) {
    if (self->unk4C & 0x40) {
        return 0;
    }
    u32 key = self->unk10[self->unk1E0].unk00;
    if (fn_005E5414(self, key, GetIndex(self)) != 0) {
        self->unk4C |= 0x8;
    } else {
        self->unk4C |= 0x10;
    }
    self->unk50 = self->unk38;
    return 0;
}
