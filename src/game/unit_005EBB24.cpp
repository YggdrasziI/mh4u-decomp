// Unit 0x005EBB24-0x005EBC28 (.text): fn_005EBB24, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 90.76 % (the original copies the kind byte with an extra mov r7, r0).

// Unit 0x005EBB24-0x005EBC28 (.text): fn_005EBB24, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkObj {
    u8 unk0;
    u8 unk1;
    u8 unk2[2];
    u8 unk4;
    u8 unk5[5];
    s8 unkA;
    u8 unkB[0x13];
    u16 unk1E;
    u8 unk20[0x268];
    u8 unk288[4];
    u16 unk28C[2];
};

struct UnkB {
    u8 unk0[0x2B];
    u8 unk2B;
};

extern void* lbl_00FB83E8;
extern UnkB* lbl_00FB6B7C;
extern u8* lbl_00FCF7EC;

extern "C" void* fn_00AF79A4(void* a);
extern "C" void fn_00B6D4D4(void* a, u32 id, int b);
extern "C" void fn_00C1E540(void* a, void* b, u32 id, int c, int d);

static inline void releaseIds(int force, u8* base, int kind, void* h) {
    for (u32 i = 0; i < 2; i++) {
        if (force == 0 && kind == 2) {
            continue;
        }
        u16* p = (u16*)(base + i * 2);
        u32 id = p[2];
        if (id == 0) {
            continue;
        }
        if (kind != 2) {
            if (h != 0) {
                fn_00B6D4D4(h, id, 1);
            }
        } else {
            fn_00C1E540(lbl_00FCF7EC, lbl_00FCF7EC + 0x5C, id, 1, 1);
        }
        p[2] = 0;
    }
}

// Clears the flag bits 0x8000 and 0x8 of 0x1E and releases the two ids at 0x28C.
extern "C" void fn_005EBB24(UnkObj* self, int force) {
    u16 flags = self->unk1E;
    s8 mode = self->unkA;
    if (mode != 1 && mode != 2) {
        if (!(flags & 0x8000)) {
            return;
        }
    }
    self->unk1E = flags & ~0x8000 & ~0x8;
    if (self->unk4 == 1 && self->unk0 == 1 && self->unk1 == 3) {
        void* h = fn_00AF79A4(lbl_00FB83E8);
        releaseIds(force, self->unk288, lbl_00FB6B7C->unk2B, h);
    }
}
