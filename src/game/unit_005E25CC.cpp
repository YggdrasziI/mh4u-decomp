// Unit 0x005E25CC-0x005E26F0 (.text): fn_005E25CC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 94.14 % (the halfword store at 0x1BE: add plus strh in the original, pool offset in ours).

// Unit 0x005E25CC-0x005E26F0 (.text): fn_005E25CC, written from the original assembly
// (region batch, 2026-12-18). Names are not proven. NonMatching (94.14 %): the
// halfword store at 0x1BE is `add r1, r4, #0x100; strh r2, [r1, #0xBE]` in the original;
// a plain u16 field gives `ldr rX, =0x1BE; strh [rX, r4]`, the bitfields below give the
// add form but an extra dead `ldrh` and a different literal pool order.

#include "types.h"

extern u32 lbl_0104DF90;
extern const u8 lbl_00E395C4[];
extern const u8 lbl_00E39820[];

extern "C" void __aeabi_memclr4(void* arg0, u32 arg1);

struct UnkEntry {
    void* unk0;
    u32 unk4;
};

struct Vec2 { float x, y; };

// The 0xF0-byte block at 0x120, cleared by __aeabi_memclr4 (size argument) then set up.
struct UnkSub {
    u8 pad0[0x8];
    u32 unk8;
    u8 padC[0x30 - 0xC];
    Vec2 unk30;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u8 pad4C[0x60 - 0x4C];
    u32 unk60;
    u8 pad64[0x4];
    u32 unk68;
    u8 pad6C[0x94 - 0x6C];
    u32 unk94;
    u32 unk98;
    u8 pad9C[0x2];
    u16 unk9E_0 : 1;
    u16 unk9E_1 : 15;
    u8 padA0[0xC8 - 0xA0];
    const u8* unkC8;
    const u8* unkCC;
    u8 padD0[0xF0 - 0xD0];
};

struct Unk {
    u8 pad0[0x4];
    u32 unk4;
    u8 pad8[0x8];
    UnkEntry* unk10;
    u8 pad14[0x120 - 0x14];
    UnkSub unk120;
    void* unk210[1];
};

extern "C" void fn_005E25CC(Unk* self) {
    u32 i;
    __aeabi_memclr4(&self->unk120, sizeof(UnkSub));
    for (i = 0; i < self->unk4; i++) {
        self->unk210[i] = self->unk10[i].unk0;
    }
    self->unk120.unk98 = (self->unk120.unk98 & ~0x1F) | 4;
    self->unk120.unk9E_0 = 1;
    self->unk120.unk9E_1 = 0;
    self->unk120.unk38 = lbl_0104DF90;
    self->unk120.unk40 = 0;
    self->unk120.unk44 = 0;
    self->unk120.unk48 = 0;
    *(u8*)&self->unk120.unk3C = 0;
    self->unk120.unk94 |= 0x180;
    self->unk120.unk3C = (self->unk120.unk3C & ~0xC0000000) | 0x40000000;
    self->unk120.unk60 = 1;
    self->unk120.unk8 |= 8;
    self->unk120.unk68 |= 3;
    self->unk120.unk30.y = 1.0f;
    self->unk120.unk30.x = 0.0f;
    self->unk120.unkCC = lbl_00E395C4;
    self->unk120.unkC8 = lbl_00E39820;
}
