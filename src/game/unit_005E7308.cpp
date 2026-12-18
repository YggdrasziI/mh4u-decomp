// Unit 0x005E7308-0x005E759C (.text): fn_005E7308, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 98.96 % (case 7 loads pos->unk18 early and schedules the mode load one slot up).

// Unit 0x005E7308-0x005E759C (.text): fn_005E7308, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkBits {
    void* items[10];
    u32 bits[1];
};

struct UnkTable {
    u32 unk00;
    UnkBits b;
};

struct UnkPos {
    s32 x;
    s32 y;
    s32 unk08;
    u8 pad0C[0x18 - 0x0C];
    u8* unk18;
};

struct UnkGlobal {
    u8 pad00[3];
    u8 unk03;
    u8 pad04[0x18 - 0x04];
    s32 unk18;
};

struct UnkSelf {
    u8 pad00[2];
    u8 unk02;
};

extern UnkTable lbl_0108FCC0;
extern void* lbl_01090E04[7];
extern UnkGlobal lbl_00EED198;
extern UnkPos lbl_01090B20;
extern UnkPos lbl_01090B3C;

extern "C" void fn_00AE63C8(void*, int, int);
extern "C" void fn_00AE53E0(void*, int);
extern "C" void fn_00600AE8(void);
extern "C" void fn_00288FAC(int, int, int, int, int, int);
extern "C" void fn_00605DEC(int, int);
extern "C" void fn_0060D924(void);
extern "C" void fn_0061A2B8(void*, int, int);
extern "C" void fn_00616798(void*);
extern "C" void fn_00616B24(void*);
extern "C" void fn_00616E10(void*);
extern "C" void fn_005EDBC4(int, int, int, int, int, int, int);
extern "C" void fn_00298560(int, int, u16);

// Clears bit i of the 10-bit set.
static inline void resetBit(UnkBits* b, u32 i) {
    if (i < 10) {
        b->bits[i >> 5] &= ~(1 << (i - (i >> 5) * 32));
    }
}

// The item pointer is read through a local declared in the loop and the bit is
// cleared through the global: the original reloads the global's address for the item
// while it keeps it in a register for the bit set.
extern "C" void fn_005E7308(UnkSelf* self) {
    for (u32 i = 0; i < 10; i++) {
        UnkTable* t = &lbl_0108FCC0;
        void* item = t->b.items[i];
        resetBit(&lbl_0108FCC0.b, i);
        fn_00AE63C8(item, 1, 0x22);
    }
    for (int i = 0; i < 7; i++) {
        void* item = lbl_01090E04[i];
        fn_00AE53E0(item, 0);
        fn_00AE63C8(item, 1, 0x22);
    }
    fn_00600AE8();
    UnkPos* pos = lbl_00EED198.unk03 == 0 ? &lbl_01090B20 : &lbl_01090B3C;
    switch (self->unk02) {
    default:
    case 0:
        fn_00288FAC(0x116, 0x29, pos->y, (pos->unk08 + 5) / 6, 0, 0);
        fn_00605DEC(1, 0);
        fn_0060D924();
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        fn_00288FAC(0x116, 0x29, pos->y, (pos->unk08 + 5) / 6, 0, 0);
        fn_00605DEC(1, 1);
        fn_0060D924();
        break;
    case 7: {
        fn_00288FAC(0x116, 0x29, pos->y, (pos->unk08 + 5) / 6, 0, 0);
        fn_00605DEC(1, 1);
        s32 y = pos->y;
        if (y < 0) {
            y = 0;
        }
        s32 x = pos->x;
        if (x < 0) {
            x = 0;
        }
        int idx = x + y * 6;
        u8* p = pos->unk18 + idx * 0x130;
        s32 mode = lbl_00EED198.unk18;
        fn_0061A2B8(p, mode, 0);
        switch (mode) {
        default:
            fn_00616798(p);
            break;
        case 1:
            fn_00616B24(p);
            break;
        case 2:
            fn_00616E10(p);
            break;
        }
        fn_005EDBC4(0x136, 0x16, lbl_00EED198.unk18, 3, 0, 0, 1);
        break;
    }
    }
    int id = lbl_00EED198.unk03 == 0 ? 0x7A : 0x7B;
    fn_00298560(1, 2, (u16)id);
}
