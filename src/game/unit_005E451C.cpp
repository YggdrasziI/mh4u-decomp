// Unit 0x005E451C-0x005E4528 (.text): fn_005E451C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E451C-0x005E4528 (.text): fn_005E451C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkObj {
    u8 pad0[0x410];
    u32 unk410;
};

// Returns the word at 0x410 with its low 4 bits cleared.
extern "C" u32 fn_005E451C(UnkObj* self) {
    return self->unk410 & ~0xFu;
}
