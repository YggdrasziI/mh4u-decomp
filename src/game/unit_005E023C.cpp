// Unit 0x005E023C-0x005E0434 (.text): fn_005E023C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 93.11 % (register choice between count and key in the eight unrolled copies).

// Unit 0x005E023C-0x005E0434 (.text): fn_005E023C, written from the original assembly
// (2026-12-18). Names are not proven. NonMatching (93.11 %): uniform loop form, mirror of
// fn_005E26F0; the count/key registers of some unrolled copies differ.

#include "types.h"

struct UnkKey {
    u32 index : 12;
    u32 rest : 20;
};

extern const UnkKey lbl_00E39488[8];
extern const u32 lbl_00E3128C;

extern "C" void __aeabi_memcpy4(void* dst, void* src, u32 size);

struct UnkState {
    u8 unk000[0xD0];
    u32 unkD0[8];      // 0xD0
    u32 unkF0[0x400];  // 0xF0
};

struct Unk005E023C {
    u8 unk000[4];
    u32 unk4;              // 0x4
    u8 unk008[0x120 - 0x8];
    UnkState unk120;       // 0x120
    UnkState unk1210[5];   // 0x1210
    u8 unk66C0[0x66E8 - 0x66C0];
    u32 unk66E8;           // 0x66E8
};

static inline const u32& min_ref(const u32& a, const u32& b) {
    const u32* p = (a > 0x400) ? &b : &a;
    return *p;
}

extern "C" void fn_005E023C(Unk005E023C* self, int full) {
    self->unk66E8--;
    u32 n = self->unk66E8;
    if (full) {
        __aeabi_memcpy4(&self->unk120, &self->unk1210[n], 0xF0 + min_ref(self->unk4, lbl_00E3128C) * 4);
    } else {
        __aeabi_memcpy4(&self->unk120, &self->unk1210[n], 0xF0);
        for (int i = 0; i < 8; i++) {
            self->unk120.unkF0[lbl_00E39488[i].index] = self->unk1210[self->unk66E8].unkD0[i];
        }
    }
}
