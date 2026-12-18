// Unit 0x005E49A0-0x005E49B0 (.text): fn_005E49A0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E49A0-0x005E49B0 (.text): fn_005E49A0, returns the word at 0x420 with its low
// four bits cleared plus 0x40, written from the original assembly (region batch,
// 2026-12-18). Names are not proven.

#include "types.h"

struct UnkObj {
    u8 pad0[0x420];
    u32 unk420;
};

extern "C" u32 fn_005E49A0(UnkObj* self) {
    return (self->unk420 & ~0xF) + 0x40;
}
