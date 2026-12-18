// Unit 0x005E4984-0x005E4990 (.text): fn_005E4984, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E4984-0x005E4990 (.text): fn_005E4984, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkObj {
    u8 pad0[0x38];
    u32 unk38;
    u8 pad3C[0xF0 - 0x3C];
    u32 unkF0;
};

// Copies the word at 0x38 to 0xF0.
extern "C" void fn_005E4984(UnkObj* self) {
    self->unkF0 = self->unk38;
}
