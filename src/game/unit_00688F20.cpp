// Unit 0x00688F20-0x00688FFC (.text): fn_00688F20, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

// One 12-byte record of the tables lbl_00F3C85C points to (the list ends with a
// record whose first byte is zero).
struct UnkEntry {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[9];
};

struct UnkTable {
    u32 unk0;
    UnkEntry* unk4;
};

extern UnkTable* lbl_00F3C85C[];

struct UnkObj {
    u8 pad0[0x140];
    u8 unk140;
    u8 pad141[0x1B4 - 0x141];
    u32 unk1B4;
    u8 pad1B8[0x1BC - 0x1B8];
    float unk1BC;
    u8 unk1C0;
    u8 pad1C1[0x797E - 0x1C1];
    u8 unk797E;
};

struct UnkOwner {
    u8 pad0[0xE28];
    UnkObj* unkE28;
};

// Sets the float at 0x1BC of the object at [arg1, #0xE28] to 1.0 when a record of the
// table chosen by the id byte reached from [arg0, #0x137C] fits that object. The object
// is read through arg1 at each use: with a local pointer armcc hoists the address of
// field 0x797E out of the loop and needs one more register.
extern "C" void fn_00688F20(u8* arg0, UnkOwner* arg1) {
    u8* p = *(u8**)(arg0 + 0x137C);
    if (p == 0) {
        return;
    }
    u32 id = (*(u8**)(p + 4))[1];
    if (arg1->unkE28->unk140 == 0) {
        return;
    }
    if ((arg1->unkE28->unk1B4 & 1) == 0) {
        return;
    }
    if (id >= 0x41) {
        return;
    }
    UnkTable* table = lbl_00F3C85C[id];
    if (table == 0) {
        return;
    }
    UnkEntry* entries = table->unk4;
    if (entries == 0) {
        return;
    }
    s16 i;
    for (i = 0; entries[i].unk0 != 0; i++) {
        if (arg1->unkE28->unk1C0 == entries[i].unk0) {
            if (entries[i].unk1 == 0 || arg1->unkE28->unk797E == entries[i].unk2) {
                arg1->unkE28->unk1BC = 1.0f;
                return;
            }
        }
    }
}
