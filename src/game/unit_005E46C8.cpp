// Unit 0x005E46C8-0x005E47B4 (.text): fn_005E46C8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 99.82 % (two global loads in swapped registers).

// Unit 0x005E46C8-0x005E47B4 (.text): fn_005E46C8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 99.82 % (the two global loads swap r3/r12; the sum D4 + D0 is formed
// as D0 + D4 whatever the source order).

#include "types.h"

extern u32 lbl_010571D0;
extern u32 lbl_010571D4;

// Word at 0x18 of the first argument: a halfword and a 15-bit field.
struct UnkA18 {
    u32 lo : 16;
    u32 hi : 15;
    u32 pad31 : 1;
};

struct UnkA {
    u32 unk0;
    u32 unk4;
    u8 pad8[0x18 - 0x8];
    UnkA18 unk18;
    u32 pad1C_0 : 28;
    u32 kind : 4;   // 0x1C
};

// Word at 0x18 of the second argument: two halfwords.
struct UnkB18 {
    u32 lo : 16;
    u32 hi : 16;
};

struct UnkB {
    u32 unk0;
    u32 unk4;
    u8 pad8[0x18 - 0x8];
    UnkB18 unk18;
};

// Word at 0x128.
struct Unk128 {
    u32 mode : 3;
    u32 dirty : 1;
    u32 flags : 12;
    u32 pad16 : 16;

    void setDirty() { dirty = 1; }
};

struct Unk005E46C8 {
    u8 pad000[0x120];
    UnkA* unk120;
    UnkB* unk124;
    Unk128 unk128;
    u8 pad12C[0x14C - 0x12C];
    u16 unk14C;
    u16 unk14E;
    u8 pad150[0x188 - 0x150];
    u32 unk188;
    u8 pad18C[0x1C4 - 0x18C];
    u32 unk1C4;
};

// Binds a and b with flags (12 bits of 0x128) unless already bound; stamps both with
// the sum of the two globals, sets the kind (0x1C4) and copies the size halfwords.
// The time sum is written twice (CSE'd): one local gives other code. Setting the
// dirty bit through a member function keeps the reload of 0x128 after the 0x120 store.
extern "C" void fn_005E46C8(Unk005E46C8* self, UnkA* a, UnkB* b, u32 flags) {
    if (self->unk120 == a && self->unk124 == b && self->unk128.flags == flags &&
        self->unk128.mode == 1) {
        return;
    }
    self->unk124 = b;
    self->unk128.mode = 1;
    self->unk128.flags = flags;
    if (a != 0) {
        a->unk4 = lbl_010571D4 + lbl_010571D0;
    }
    u32 kind;
    if (a != 0) {
        kind = a->kind;
    } else {
        kind = 0xB;
    }
    if (self->unk1C4 != kind) {
        self->unk1C4 = kind;
        self->unk188 |= 3;
    }
    if (b != 0) {
        b->unk4 = lbl_010571D4 + lbl_010571D0;
    }
    self->unk120 = a;
    self->unk128.setDirty();
    u16 lo;
    u16 hi;
    if (a != 0) {
        lo = a->unk18.lo;
        hi = a->unk18.hi;
    } else {
        lo = b->unk18.lo;
        hi = b->unk18.hi;
    }
    self->unk14C = lo;
    self->unk14E = hi;
}
