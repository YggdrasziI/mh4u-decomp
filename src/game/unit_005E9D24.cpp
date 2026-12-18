// Unit 0x005E9D24-0x005EA064 (.text): fn_005E9D24, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 99.33 % (two register swaps among r1-r3).

// Unit 0x005E9D24-0x005EA064 (.text): fn_005E9D24, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkList {
    void* unk00[10];
    u32 unk28[1];

    void* get(u32 i) { return unk00[i]; }
    void clear(u32 i) {
        if (i < 10) {
            u32 w = i >> 5; unk28[w] &= ~(1 << (i - w * 32));
        }
    }
};

struct UnkMgr {
    u32 unk00;
    UnkList unk04;
};

struct UnkCell {
    u8 unk000[0x129];
    u8 unk129;
    u8 unk12A[0x130 - 0x12A];
};

struct UnkGrid {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0C[0x18 - 0x0C];
    UnkCell* unk18;
};

struct UnkState {
    u8 unk00[0x10];
    s32 unk10;
    s32 unk14;
    s32 unk18;
};

struct UnkSelf {
    u8 unk00[2];
    u8 unk02;
};

extern UnkMgr lbl_0108FCC0;
extern void* lbl_01090E04[7];
extern void* lbl_01090EC0[2];
extern u8 lbl_01090B94;
extern u8 lbl_01090B64;
extern u8 lbl_01090B74;
extern u8 lbl_01090B84;
extern UnkState lbl_00EED198;
extern UnkGrid lbl_01090B20;
extern u8 lbl_01090B58;
extern u8 lbl_00EED1A0;

extern "C" void fn_00AE63C8(void*, int, int);
extern "C" void fn_00AE53E0(void*, int);
extern "C" void fn_00605DEC(int, int);
extern "C" void fn_00D94860(void*, int, int);
extern "C" void fn_002EDBF4(void*);
extern "C" void fn_0061A2B8(UnkCell*, int, int);
extern "C" void fn_00616798(UnkCell*);
extern "C" void fn_00616B24(UnkCell*);
extern "C" void fn_00616E10(UnkCell*);
extern "C" void fn_005EDBC4(int, int, int, int, int, int, int);
extern "C" void fn_005EDCBC(void);
extern "C" void fn_0060A360(int, int, int);
extern "C" void fn_005F0F24(int, int, void*, void*);
extern "C" void fn_00288FAC(int, int, int, int, int, int);
extern "C" void fn_00298560(int, int, int);

static inline s32 getIndex(UnkGrid* g) {
    s32 y = g->unk04;
    if (y < 0) y = 0;
    s32 x = g->unk00;
    if (x < 0) x = 0;
    return x + y * 6;
}

static inline UnkCell* getCell(UnkGrid* g) {
    return &g->unk18[getIndex(g)];
}

extern "C" void fn_005E9D24(UnkSelf* self_) {
    // A copy of the parameter: the first loop then keeps the entry in r0 across
    // the bit clear, as in the original.
    UnkSelf* self = self_;
    for (u32 i = 0; i < 10; i++) {
        UnkMgr* mgr = &lbl_0108FCC0;
        void* p = mgr->unk04.get(i);
        lbl_0108FCC0.unk04.clear(i);
        fn_00AE63C8(p, 1, 0x22);
    }
    for (int i = 0; i < 7; i++) {
        void* p = lbl_01090E04[i];
        fn_00AE53E0(p, 0);
        fn_00AE63C8(p, 1, 0x22);
    }
    for (int i = 0; i < 2; i++) {
        void* p = lbl_01090EC0[i];
        fn_00AE53E0(p, 0);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_00605DEC(0, 0);
    fn_00D94860(&lbl_01090B94, 0x14, 0);
    fn_00D94860(&lbl_01090B94, 0x18, 0);
    fn_00D94860(&lbl_01090B94, 0x1A, 0);
    fn_00D94860(&lbl_01090B94, 0x16, 0);
    fn_002EDBF4(&lbl_01090B64);
    fn_002EDBF4(&lbl_01090B74);
    fn_002EDBF4(&lbl_01090B84);

    switch (self->unk02) {
    default:
        if (lbl_01090B20.unk08 > 0) {
            // Byte index into the cell array: 0x129 + idx * 0x130 stays one
            // offset register (ldr =0x129), as in the original.
            if (((u8*)lbl_01090B20.unk18)[getIndex(&lbl_01090B20) * 0x130 + 0x129] != 0) {
                int mode = lbl_00EED198.unk18;
                UnkCell* c = getCell(&lbl_01090B20);
                fn_0061A2B8(c, mode, 0);
                switch (mode) {
                default:
                    fn_00616798(c);
                    break;
                case 1:
                    fn_00616B24(c);
                    break;
                case 2:
                    fn_00616E10(c);
                    break;
                }
            }
            fn_005EDBC4(0x136, 0x16, lbl_00EED198.unk18, 3, 2, 0, 1);
        } else {
            fn_005EDCBC();
        }
        break;
    case 1:
        fn_0060A360(0, lbl_00EED198.unk10, 0);
        break;
    case 2:
        fn_0060A360(0, lbl_00EED198.unk10, 1);
        fn_005F0F24(0, lbl_00EED198.unk14, &lbl_00EED1A0, &lbl_01090B58);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    }
    int v = lbl_01090B20.unk08 + 5;
    if (v > 0xB) {
        fn_00288FAC(0x116, 0x29, lbl_01090B20.unk04, v / 6, 0, 0);
    }
    fn_00298560(1, 2, 0x84);
}
