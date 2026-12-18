// Unit 0x005E588C-0x005E590C (.text): fn_005E588C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 98.50 % (registers of the 0x236 constant and the slot id swapped).

// Unit 0x005E588C-0x005E590C (.text): fn_005E588C, a leaf function with a loop,
// written from the original assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 98.50 % (the 0x236 offset and the slot id temporary swap r12 and r4).

#include "types.h"

// One 20-byte record per id.
struct UnkRecord {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0x10];
};

extern UnkRecord lbl_00F029E4[];

struct UnkOwner {
    u8 unk0[0xE30];
    u8* mSlots;  // 0xE30
};

// A 4-byte entry of the array at 0x236 of the object at owner+0xE30.
struct UnkSlot {
    u16 id;
    s16 value;
};

// The helpers read owner->mSlots themselves (a local copy of the pointer gives
// another schedule); the byte offset in a local keeps 0x236 in a register.
static inline u16 slotId(UnkOwner* o, u16 i) {
    int off = i * 4 + 0x236;
    return *(u16*)(o->mSlots + off);
}

// Through a slot pointer: `addeq r0, r0, base; ldrsh r0, [r0, #2]` as in the original.
static inline s16 slotValue(UnkOwner* o, u16 i) {
    int off = i * 4 + 0x236;
    UnkSlot* e = (UnkSlot*)(o->mSlots + off);
    return e->value;
}

// Not matching: register allocation of 0x236 and the slot id differs.
extern "C" int fn_005E588C(void* self, UnkOwner* owner, int id, int extended) {
    int n = extended ? 0x2E : 0x20;
    for (int i = 0; i < n; i++) {
        if (slotId(owner, i) == id) {
            if (lbl_00F029E4[id].unk2 & 0x40) {
                return 0xFF;
            }
            return slotValue(owner, i);
        }
    }
    return 0;
}
