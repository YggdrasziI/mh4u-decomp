// Unit 0x005E26F0-0x005E28BC (.text): fn_005E26F0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E26F0-0x005E28BC (.text): fn_005E26F0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Read-only table of eight words; only their low 12 bits are used here, as an index.
struct UnkKey {
    u32 index : 12;
    u32 rest : 20;
};

extern const UnkKey lbl_00E39488[8];

extern "C" void __aeabi_memcpy4(void* dst, void* src, u32 size);

// One record of the array at 0x1210, 0x10F0 bytes each.
struct UnkEntry {
    u8 unk000[0xD0];
    u32 unkD0[8];  // 0xD0
    u8 unkF0[0x10F0 - 0xF0];
};

struct Unk005E26F0 {
    u8 unk000[4];
    u32 unk4;           // 0x4
    u8 unk008[0x120 - 0x8];
    u8 unk120[0xF0];    // 0x120
    u32 unk210[0x400];  // 0x210
    UnkEntry unk1210[5]; // 0x1210
    u8 unk66C0[0x66E8 - 0x66C0];
    u32 unk66E8;        // 0x66E8
};

extern "C" void fn_005E26F0(Unk005E26F0* self, int full) {
    if (full) {
        __aeabi_memcpy4(&self->unk1210[self->unk66E8], self->unk120, 0xF0 + self->unk4 * 4);
    } else {
        __aeabi_memcpy4(&self->unk1210[self->unk66E8], self->unk120, 0xF0);
        for (int i = 0; i < 8; i++) {
            self->unk1210[self->unk66E8].unkD0[i] = self->unk210[lbl_00E39488[i].index];
        }
    }
    self->unk66E8++;
}
