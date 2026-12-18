// Unit 0x005E5218-0x005E5240 (.text): fn_005E5218, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E5218-0x005E5240 (.text): fn_005E5218, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
//
// Its address is a literal-pool word at 0x005E5860 and 0x00CF9D84 (taken as a
// callback, no direct call). The zero goes to r2, not r1: r1 is live to the
// end, which a two-word __value_in_regs result returning (self, arg) unchanged
// reproduces. The real signature is not known.

#include "types.h"

struct UnkObj {
    u8 pad0[0xC];
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
};

// Returned in r0 and r1.
struct UnkPair {
    UnkObj* self;
    u32 arg;
};

// Clears the eight words at 0xC..0x28 and returns both arguments unchanged.
extern "C" __value_in_regs UnkPair fn_005E5218(UnkObj* self, u32 arg) {
    self->unkC = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1C = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk28 = 0;
    UnkPair r;
    r.self = self;
    r.arg = arg;
    return r;
}
