// Unit 0x005E59F4-0x005E5AF4 (.text): fn_005E59F4, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.
// NonMatching: 93.37 % (register allocation of the table pointer, the 0x236 offset and the temporaries).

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

// The byte offset is computed apart from the base: armcc then keeps 0x236 in a register
// and loads with [base, offset] as the original does.
static inline u16 slotId(const u8* s, u16 i) {
    int off = i * 4 + 0x236;
    return ((const UnkSlot*)(s + off))->id;
}

static inline s16 slotValue(const u8* s, u16 i) {
    int off = i * 4 + 0x236;
    return ((const UnkSlot*)(s + off))->value;
}

// Not matching: register allocation differs (see the report).
extern "C" int fn_005E59F4(void* self, UnkOwner* owner, int id, int extended) {
    UnkRecord* rec = &lbl_00F029E4[id];
    const u8* s = owner->mSlots;
    int empty = 0;
    int i;
    if (rec->unk0 == 1 || (rec->unk0 == 4 && id != 0x7C && id != 0x7D)) {
        for (i = 0; i < 8; i++) {
            if (slotId(s, i) == id) {
                if (rec->unk2 & 0x40) {
                    return 0xFF;
                }
                int v = rec->unk3;
                return v - slotValue(s, i);
            }
            if (slotId(s, i) == 0) {
                empty = 1;
            }
        }
    }
    int n = extended ? 0x28 : 0x20;
    for (i = 8; i < n; i++) {
        if (slotId(s, i) == id) {
            if (rec->unk2 & 0x40) {
                return 0xFF;
            }
            int v = rec->unk3;
            return v - slotValue(s, i);
        }
        if (slotId(s, i) == 0) {
            empty = 1;
        }
    }
    if (empty) {
        return rec->unk3;
    }
    return -1;
}
