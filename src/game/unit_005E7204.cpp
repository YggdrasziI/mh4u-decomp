// Unit 0x005E7204-0x005E7308 (.text): fn_005E7204, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 94.48 % (registers of self and the loop counters in the two loop copies).

// Unit 0x005E7204-0x005E7308 (.text): fn_005E7204, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkGlobal {
    u8 pad0[0x2B];
    u8 unk2B;
};

extern UnkGlobal* lbl_00FB6B7C;

struct UnkSlot {
    u16 id;
    u16 unk2;
};

extern "C" void fn_005F946C(UnkSlot* self, int arg1);
extern "C" void fn_005EEA3C(UnkSlot* self, int count);
// Moves the next used slot (id != 0) down into each free slot of the n slots and
// counts the used slots. NonMatching (94.48 %): the original keeps self in r4 (moved
// there in the prologue) and iterates with r4, the call argument copied to r0; here
// the iterator is a new register per branch.
static inline int Compact(UnkSlot* slots, int n) {
    int count = 0;
    UnkSlot* p = slots;
    for (int i = n; i != 0; i--, p++) {
        if (p->id != 0) {
            count++;
            continue;
        }
        UnkSlot* q = p + 1;
        for (int j = i - 1; j != 0; j--, q++) {
            if (q->id != 0) {
                *(u32*)p = *(u32*)q;
                count++;
                q->id = 0;
                q->unk2 = 0;
                break;
            }
        }
    }
    return count;
}
extern "C" void fn_005E7204(UnkSlot* self, int arg1) {
    if (arg1 != 0) {
        fn_005F946C(self, arg1);
    } else {
        int count;
        if (lbl_00FB6B7C->unk2B == 1) {
            count = Compact(self, 0x20);
        } else {
            count = Compact(self, 0x18);
        }
        fn_005EEA3C(self, count);
    }
}
