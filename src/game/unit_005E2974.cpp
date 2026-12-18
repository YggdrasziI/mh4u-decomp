// Unit 0x005E2974-0x005E29DC (.text): fn_005E2974, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E2974-0x005E29DC (.text): fn_005E2974, stores a four-word value at 0x12C when
// it differs from the one held and sets bit 3 of the flags at 0x128, written from the
// original assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// A four-word value compared field by field (third word, second, first, fourth) and copied
// field by field. The inline operators give the original register choice: the same tests
// and copies written directly in the function keep the first word in r2 instead of r3.
struct Unk4 {
    u32 x;
    u32 y;
    u32 z;
    u32 w;

    bool operator==(const Unk4& o) const { return z == o.z && y == o.y && x == o.x && w == o.w; }
    bool operator!=(const Unk4& o) const { return !(*this == o); }
    Unk4& operator=(const Unk4& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

struct UnkObj {
    u8 pad0[0x128];
    u32 unk128;
    Unk4 unk12C;
};

extern "C" void fn_005E2974(UnkObj* self, const Unk4* v) {
    if (*v != self->unk12C) {
        self->unk12C = *v;
        self->unk128 |= 8;
    }
}
