// Unit 0x005E7B40-0x005E7EF0 (.text): fn_005E7B40, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 97.84 % (the original reloads lbl_00FB6B7C in case 9; switch index in r1 in case 10).

// Unit 0x005E7B40-0x005E7EF0 (.text): fn_005E7B40, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkEntry {
    u16 unk0;
    u16 unk2;
};

struct UnkSub {
    u8 pad0[0xE30];
    u8* unkE30;
};

// A large state object; it extends past the 0x100 bytes of its symbol.
struct UnkGame {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x7 - 0x2];
    u8 unk7;
    u8 pad8[0xA - 0x8];
    s8 unkA;
    u8 padB[0x16 - 0xB];
    s16 unk16;
    u8 pad18[0x1D0 - 0x18];
    UnkSub* unk1D0;
    u8 pad1D4[0x334 - 0x1D4];
    u8 unk334;
    u8 pad335[0x45C - 0x335];
    u8 unk45C;
    u8 unk45D;
    u8 unk45E;
};

struct UnkA {
    u8 pad0[0xE4];
    s8 unkE4;
    s8 unkE5;
    u8 padE6[0xF6 - 0xE6];
    s8 unkF6;
};

struct UnkB {
    u8 pad0[0xF1];
    s8 unkF1;
    s8 unkF2;
};

struct UnkObj {
    u8 pad0[0x2B];
    u8 unk2B;
    u8 pad2C[0x2F - 0x2C];
    s8 unk2F;
};

extern UnkGame lbl_0108B9BC;
extern UnkA lbl_0108BABC;
extern UnkB lbl_0108BEBC;
extern UnkObj* lbl_00FB6B7C;
extern void* lbl_00FB83E8;

extern "C" int fn_00B892D8(void);
extern "C" void fn_00BA7738(void);
extern "C" void fn_005FBD4C(void);
extern "C" void fn_0029B020(int, int, int);
extern "C" void fn_006013E0(void);
extern "C" void fn_005F1B24(void);
extern "C" int fn_002A4A68(void);
extern "C" void fn_005F3254(UnkGame*);
extern "C" void fn_005EF8DC(UnkGame*);
extern "C" void fn_00608440(UnkGame*);
extern "C" void fn_005FDB34(UnkGame*);
extern "C" void fn_0060D57C(UnkGame*);
extern "C" void fn_005FC0E0(UnkGame*);
extern "C" void fn_005FCF6C(UnkGame*);
extern "C" void fn_0060B6EC(UnkGame*);
extern "C" void fn_00605BE0(UnkGame*);
extern "C" void fn_005F8E1C(UnkGame*);
extern "C" void fn_0026D7F0(int, int, int, int);
extern "C" int fn_00AF9AB0(void*, int);
extern "C" void fn_00283290(void);
extern "C" void fn_0026F46C(u8*);
extern "C" void fn_0060C76C(UnkSub*, UnkEntry*, int, int);
extern "C" void fn_0026F7BC(int, int, int, int, int);
extern "C" void fn_00273218(int);
extern "C" void fn_0060CCFC(void);
extern "C" void fn_00602A94(void);

// Reading the byte through a no-argument helper returning int gives the original's
// argument order (the value is loaded before the object pointer).
static inline int hS() {
    return lbl_00FB6B7C->unk2F;
}

// Empty functions removed by the link (the calls became `mov r0, r0`).
__declspec(noinline) static void fn_inline_005E7D04(UnkGame*) {}
__declspec(noinline) static void fn_inline_005E7D54(UnkGame*) {}

extern "C" void fn_005E7B40(void) {
    UnkGame* g = &lbl_0108B9BC;
    if (fn_00B892D8()) {
        fn_00BA7738();
        return;
    }
    switch (g->unk0) {
    case 0:
        fn_005FBD4C();
        fn_0029B020(1, 0, 0);
        fn_0029B020(4, 1, 0);
        if (g->unk45C) {
            fn_006013E0();
        }
        if (g->unk45D) {
            fn_005F1B24();
        }
        break;
    case 1:
        switch (g->unkA) {
        case 0xE:
            if (g->unk1 != 0) {
                break;
            }
        default:
        def:
            fn_0029B020(1, 0, 0);
            fn_0029B020(4, 1, 0);
            break;
        case 0x2E:
            if (!fn_002A4A68()) {
                goto def;
            }
            fn_0029B020(4, 1, 0);
            break;
        }
        switch (g->unkA) {
        case 0:
            fn_005F3254(g);
            break;
        case 1:
            fn_005EF8DC(g);
            break;
        case 2:
            fn_00608440(g);
            break;
        case 6:
            fn_005FDB34(g);
            break;
        case 7:
            fn_inline_005E7D04(g);
            break;
        case 8:
            fn_0060D57C(g);
            break;
        case 0xD:
            fn_005FC0E0(g);
            break;
        case 4:
            fn_005FCF6C(g);
            break;
        case 5:
            fn_inline_005E7D54(g);
            break;
        case 9: {
            if (lbl_00FB6B7C->unk2B == 1) {
                int t = fn_00AF9AB0(lbl_00FB83E8, hS());
                fn_0026D7F0(lbl_0108BABC.unkF6, lbl_0108BEBC.unkF1, lbl_0108BEBC.unkF2, t);
            } else {
                fn_0026D7F0(lbl_0108BABC.unkF6, lbl_0108BEBC.unkF1, lbl_0108BEBC.unkF2, 0);
            }
            break;
        }
        case 0xA: {
            u8* sub = g->unk1D0->unkE30;
            fn_00283290();
            UnkEntry* e = 0;
            switch (g->unk16) {
            case 0: e = (UnkEntry*)(sub + 0x1C0); break;
            case 1: e = (UnkEntry*)(sub + 0xE0); break;
            case 2: e = (UnkEntry*)(sub + 0x70); break;
            case 3: e = (UnkEntry*)(sub + 0x8C); break;
            case 4: e = (UnkEntry*)(sub + 0xA8); break;
            case 5: e = (UnkEntry*)(sub + 0xC4); break;
            case 6: e = (UnkEntry*)(sub + 0xFC); break;
            }
            if (e == 0) {
                break;
            }
            fn_0026F46C(sub);
            if (e->unk2 == 0) {
                fn_00273218(0);
                break;
            }
            fn_0060C76C(g->unk1D0, e, lbl_0108BABC.unkE4, 0);
            fn_0026F7BC(0, 0, 0, lbl_0108BABC.unkE4 + 1, lbl_0108BABC.unkE5);
            break;
        }
        case 0xC:
            fn_0060B6EC(g);
            break;
        case 0x2D:
            fn_005F8E1C(g);
            break;
        case 0x2E:
            fn_00605BE0(g);
            break;
        }
        if (g->unk45E) {
            fn_0060CCFC();
        }
        if (g->unk334 == 1) {
            g->unk7 = 0;
            fn_005FBD4C();
        } else {
            fn_00602A94();
        }
        break;
    }
}
