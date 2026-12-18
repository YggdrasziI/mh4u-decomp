// Unit 0x005E5240-0x005E5260 (.text): fn_005E5240, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E5240-0x005E5260 (.text): fn_005E5240, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct Unk005E5240 {
    u8 unk00[0x4C];
    u32 unk4C; // 0x4C flags
};

// Unless bit 0x40 is set, clears bit 0x10 if set, else bit 0x8.
extern "C" void fn_005E5240(Unk005E5240* self) {
    u32 flags = self->unk4C;
    if (flags & 0x40) {
        return;
    }
    if (flags & 0x10) {
        flags &= ~0x10;
    } else {
        flags &= ~0x8;
    }
    self->unk4C = flags;
}
