// Unit 0x002B6638-0x002B67F0 (.text): fn_002B6638, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.
// NonMatching: 96.97 % (the load of unk168 is hoisted above the q test and shared by both arms).

#include "types.h"

extern u32 lbl_010571D0;
extern u32 lbl_010571D4;

// Word at 0x15C: a byte tested and cleared, and a 2-bit field set to 1 on each change.
struct UnkState {
    u32 unk0 : 8;
    u32 pad8 : 22;
    u32 mode : 2;
};

// Word at 0x4 of the second argument; only the bits used here are named.
struct UnkFlags {
    u32 pad0 : 17;
    u32 b17 : 1;
    u32 pad18 : 14;
};

struct UnkArg {
    u32 unk0;
    UnkFlags flags;  // 0x4
};

struct UnkQ {
    u32 unk0;
    u32 unk4;
};

struct Unk002B6638 {
    u8 pad000[0x15C];
    UnkState unk15C;
    u32 unk160;
    u32 unk164;
    UnkQ* unk168;
    u8 pad16C[0x1B8 - 0x16C];
    u32 unk1B8;
    u8 pad1BC[0x554 - 0x1BC];
    u32 unk554;
    u32 unk558;
    u32 unk55C;
    u32 unk560;
    u32 unk564;
    u32 pad568[2];
    u32 unk570;
    u8 pad574[0x588 - 0x574];
    UnkQ* unk588;
    u8 pad58C[0x5F4 - 0x58C];
    UnkQ* unk5F4;

    // Inline helpers: their forms (reference, zero argument, local copy) are what
    // gives the original register allocation; their names are not known.
    bool isKind9() { return (unk1B8 & 0x1F) == 9; }
    void set164(const u32& v, u32 zero) {
        if (unk164 != v || unk15C.unk0) {
            unk15C.unk0 = zero;
            unk164 = v;
            unk15C.mode = 1;
        }
    }
    void set168(UnkQ* v) {
        UnkQ* n = v;
        if (unk168 != n) {
            unk168 = n;
            unk15C.mode = 1;
        }
    }
};

// Picks the value of 0x164 from the kind (0x1B8) and flag bits 3, 4 and 21 of p,
// then sets 0x168 to q (stamping q) or to one of two defaults by flag bit 17.
extern "C" void fn_002B6638(void* self, Unk002B6638* obj, UnkArg* p, UnkQ* q) {
    bool kind9 = obj->isKind9();
    u32 flags = *(u32*)&p->flags;
    u32 b21 = (flags & 0x200000) >> 21;
    if (kind9) {
        if (b21) {
            obj->set164(obj->unk564, 0);
        } else {
            obj->set164(obj->unk560, 0);
        }
    } else if (flags & 8) {
        if (flags & 0x10) {
            obj->set164(obj->unk570, 0);
        } else {
            obj->set164(obj->unk554, 0);
        }
    } else {
        if (flags & 0x10) {
            obj->set164(obj->unk558, 0);
        } else {
            obj->set164(obj->unk55C, 0);
        }
    }
    if (q) {
        if (obj->unk168 != q) {
            obj->unk168 = q;
            q->unk4 = lbl_010571D0 + lbl_010571D4;
            obj->unk15C.mode = 1;
        }
    } else if (p->flags.b17) {
        obj->set168(obj->unk588);
    } else {
        obj->set168(obj->unk5F4);
    }
}
