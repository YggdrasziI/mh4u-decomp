// Unit 0x005E6FD4-0x005E7000 (.text): fn_005E6FD4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E6FD4-0x005E7000 (.text): fn_005E6FD4, a leaf function, written from the
// original assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkEntry {
    u16 unk0;
    u16 unk2;
};

// Sub-object at 0x4 of the owner.
struct UnkSub {
    u8 unk0;
    u8 unk1;   // 0x1: index into unk14
    u8 unk2[0xE - 0x2];
    s16 unkE;  // 0xE
    u8 unk10[0x14 - 0x10];
    UnkEntry unk14[1];  // 0x14
};

struct UnkObj {
    u32 unk0;
    UnkSub unk4;
};

// Writes the current entry's halfword to *outA and the s16 at 0xE to *outB, when given.
extern "C" void fn_005E6FD4(UnkObj* self, u16* outA, int* outB) {
    UnkSub* sub = &self->unk4;
    if (outA != 0) {
        *outA = sub->unk14[sub->unk1].unk0;
    }
    if (outB != 0) {
        *outB = sub->unkE;
    }
}
