// Unit 0x005E3090-0x005E30A0 (.text): fn_005E3090, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E3090-0x005E30A0 (.text): fn_005E3090, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The fields before 0x41C are not known.
struct Unk005E3090 {
    u8 unk000[0x41C];
    u32 unk41C;
};

// Returns the word at 0x41C rounded down to 16 bytes, plus 16.
extern "C" u32 fn_005E3090(Unk005E3090* self) {
    return (self->unk41C & ~0xF) + 0x10;
}
