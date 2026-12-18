// Unit 0x005E3228-0x005E32D0 (.text): fn_005E3228, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E3228-0x005E32D0 (.text): fn_005E3228, written from the original assembly
// (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_010572D0;
extern const u8 lbl_00E39820[0x34];
extern const u8 lbl_00E395C4[0x25C];

extern "C" u32* fn_00BFCBFC(void* arg0, void* arg1, u32 arg2);

struct UnkEntry {
    void* unk0;
    u32 unk4;
};

struct Unk005E3228 {
    u8 pad0[0x10];
    UnkEntry* unk10;
    u8 pad14[0x188 - 0x14];
    u32 unk188;
    const void* unk18C;
    const void* unk190;
    u32 unk194;
    u32 unk198;
    u32 unk19C;
    u32* unk1A0;
    u8 pad1A4[0x1BC - 0x1A4];
    u32 unk1BC_0 : 8;
    u32 unk1BD : 8;
    u32 unk1BC_16 : 16;
    u8 pad1C0[0x1E0 - 0x1C0];
    u32 unk1E0;
    u8 pad1E4[0x1E8 - 0x1E4];
    const void* unk1E8;
    const void* unk1EC;
};

extern "C" void fn_005E3228(Unk005E3228* self, u32 id, u8 sub) {
    u32* res;
    if (self->unk1E0 == id && self->unk1BD == sub) {
        return;
    }
    self->unk1E0 = id;
    self->unk1BD = sub;
    res = fn_00BFCBFC(lbl_010572D0, self->unk10[id & 0xFFF].unk0, sub);
    self->unk1A0 = res;
    self->unk194 = res[0x48 / 4];
    self->unk198 = res[0x4C / 4];
    self->unk19C = res[0x50 / 4];
    self->unk190 = (res[0] & 0x80000000) ? self->unk1E8 : lbl_00E39820;
    self->unk18C = (res[0] & 0x40000000) ? self->unk1EC : lbl_00E395C4;
    self->unk188 |= 1;
}
