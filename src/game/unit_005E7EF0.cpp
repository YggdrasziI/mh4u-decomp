// Unit 0x005E7EF0-0x005E7F20 (.text): fn_005E7EF0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E7EF0-0x005E7F20 (.text): fn_005E7EF0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkObj {
    u32 unk00;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    u8 unk0C[0xE - 0xC];
    u8 unk0E;
    u8 unk0F[0x13 - 0xF];
    u8 unk13;
    u8 unk14[0x20 - 0x14];
    u32 unk20;
};

extern "C" void fn_005E7EF0(UnkObj* self, u8 a1, u32 a2) {
    self->unk06 = 0;
    self->unk04 = 0;
    self->unk0A = 0xFFFF;
    self->unk08 = 0xFFFF;
    self->unk13 = 0;
    self->unk00 = 0;
    self->unk0E = a1;
    self->unk20 = a2;
}
