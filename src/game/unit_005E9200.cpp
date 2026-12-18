// Unit 0x005E9200-0x005E92C8 (.text): fn_005E9200, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E9200-0x005E92C8 (.text): fn_005E9200, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkObj {
    u8 unk0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
};

static inline s16 wrapPos(UnkObj* self, s16 delta) {
    int off = 0x5F - self->unk4;
    s16 p = self->unk6 + off;
    if (p >= 0x60) {
        p -= 0x60;
    }
    s16 q;
    if (delta < 0) {
        q = delta + p;
        if (q < self->unk8) {
            q = self->unk8 - 1;
        }
    } else {
        q = delta + p;
        if (q >= 0x60) {
            q = 0x5F;
        }
    }
    s16 pos = q - off;
    if (pos < 0) {
        pos += 0x60;
    }
    return pos;
}

// Moves the u8 position at 0x6 by a signed step, wrapping when the count at 0x5 is 0x60.
extern "C" void fn_005E9200(UnkObj* self, s16 delta) {
    s16 pos;
    if (self->unk5 == 0x60) {
        pos = wrapPos(self, delta);
    } else if (self->unk5 > self->unk8) {
        pos = delta + self->unk6;
        if (pos < self->unk8) {
            pos = self->unk8;
        } else if (pos >= self->unk5) {
            pos = self->unk5;
        }
    } else {
        if (delta <= 0) {
            return;
        }
        pos = delta + self->unk6;
        if (pos >= self->unk5) {
            pos = self->unk5;
        }
    }
    if (pos >= 0) {
        self->unk6 = pos;
    }
}
