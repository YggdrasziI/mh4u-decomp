// Unit 0x005E800C-0x005E8050 (.text): fn_005E800C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E800C-0x005E8050 (.text): fn_005E800C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkEntry {
    u8 unk00;
    u8 unk01;
    u8 unk02[0x18 - 0x02];
};

struct UnkObj {
    u8 unk00[0x10];
    s8 unk10;
    u8 unk11[0x28 - 0x11];
    UnkEntry unk28[1];
};

extern "C" void fn_005E8050(UnkObj*);

// Sets the flag of entry `sel` and clears the others, then calls fn_005E8050.
extern "C" void fn_005E800C(UnkObj* self, int sel) {
    for (int i = 0; i < self->unk10; i++) {
        if (i == sel) {
            self->unk28[i].unk01 = 1;
        } else {
            self->unk28[i].unk01 = 0;
        }
    }
    fn_005E8050(self);
}
