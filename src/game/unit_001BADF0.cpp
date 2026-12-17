// Unit 0x001BADF0-0x001BAEB8 (.text): fn_001BADF0, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

// Object pointed to by the fields 0xD8..0xE8 of Unk001BADF0; its word at 0x4
// holds a 3-bit kind (bits 0..2) and a 6-bit flag field (bits 10..15).
struct Unk001BADF0Obj {
    u8 pad00[0x4];
    u32 kind : 3;
    u32 pad04_3 : 7;
    u32 flags : 6;
    u32 pad04_16 : 16;
    u8 pad08[0xD2C - 0x8];
    u8 unkD2C;

    bool isActive() const { return kind == 2 || kind == 1; }
    bool isBlocked() const { return kind == 2 && (flags & 0x12) == 0x12; }
};

struct Unk001BADF0 {
    u8 pad00[0x30];
    u8 unk30;
    u8 pad31[0xD8 - 0x31];
    Unk001BADF0Obj* unkD8[3];
    Unk001BADF0Obj* unkE4;
    Unk001BADF0Obj* unkE8;
    u8 unkEC;
};

// Clears the byte at 0xD2C of the three objects at 0xD8.
static inline void clear(Unk001BADF0* self) {
    u32 i = 0;
    do {
        Unk001BADF0Obj* o = self->unkD8[i++];
        if (o != 0) {
            o->unkD2C = 0;
        }
    } while (i < 3);
}

extern "C" void fn_001BADF0(Unk001BADF0* self) {
    if (self->unk30 != 1) return;
    switch (self->unkEC) {
    case 0:
        if (!self->unkE4->isActive()) return;
        if (self->unkE4->unkD2C != 0) return;
        clear(self);
        break;
    case 1:
        if (!self->unkE8->isActive()) return;
        if (self->unkE8->isBlocked()) return;
        clear(self);
        break;
    }
}
