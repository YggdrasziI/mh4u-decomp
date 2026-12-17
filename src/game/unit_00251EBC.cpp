// Unit 0x00251EBC-0x00251FA8 (.text): fn_00251EBC, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.
// NonMatching: 96.53 % (pointer and value registers swapped in the clear path of unk84, so its tail is not shared).

#include "types.h"

struct UnkFlags {
    u32 unk00;
    u32 unk04;
};

struct Unk00251EBC {
    u8 pad00[0x74];
    UnkFlags* unk74[4];
    UnkFlags* unk84;
    u8 pad88[0xB0 - 0x88];
    s32 unkB0;
    u8 padB4[0xD3 - 0xB4];
    s8 unkD3;
};

// Sets or clears bits 10 and 11 of the objects of the table and of 0x84 when the state
// at 0xD3 changes.
extern "C" void fn_00251EBC(Unk00251EBC* self, s32 state) {
    if (self->unkD3 == state) {
        return;
    }
    self->unkD3 = state;
    s32 i;
    if (state == 1) {
        for (i = 0; i < self->unkB0; i++) {
            if (self->unk74[i] != 0) {
                self->unk74[i]->unk04 |= 0x400;
                self->unk74[i]->unk04 |= 0x800;
            }
        }
        if (self->unk84 != 0) {
            self->unk84->unk04 |= 0x400;
            self->unk84->unk04 |= 0x800;
        }
    } else {
        for (i = 0; i < self->unkB0; i++) {
            if (self->unk74[i] != 0) {
                self->unk74[i]->unk04 &= ~0x400;
                self->unk74[i]->unk04 &= ~0x800;
            }
        }
        if (self->unk84 != 0) {
            self->unk84->unk04 &= ~0x400;
            self->unk84->unk04 &= ~0x800;
        }
    }
}
