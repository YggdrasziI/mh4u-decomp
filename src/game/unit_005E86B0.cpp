// Unit 0x005E86B0-0x005E87A8 (.text): fn_005E86B0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E86B0-0x005E87A8 (.text): fn_005E86B0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkColor {
    UnkColor() {}
    UnkColor(u8 r_, u8 g_, u8 b_, u8 a_) {
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct UnkNode {
    u8 pad00[0x12];
    u8 unk12;
};

struct UnkInner {
    u8 pad00[0x18];
    UnkColor unk18;
};

struct UnkPart {
    u8 pad00[0x8];
    UnkInner* unk08;
    UnkNode* unk0C;
};

struct UnkModel {
    u8 pad00[0x38];
    UnkColor unk38;
};

struct UnkObj {
    u8 pad00[0x8];
    UnkModel* unk08;
    u8 pad0C[0x14 - 0xC];
    UnkPart* unk14;
};

struct UnkEntry {
    void* unk0;
    UnkObj* unk4;
};

struct UnkTable {
    u8 pad00[0x54];
    UnkEntry entries[1];
};

struct UnkGlobal {
    u8 pad000[0x334];
    u8 unk334;
    u8 pad335[0x340 - 0x335];
    int unk340;
};

extern "C" UnkGlobal* fn_0012580C();
extern "C" void fn_00AE6BCC(void*, UnkPart*);
// Sets (third argument non-zero) or clears bit `bit` (< 20) of the word at 0x50.
// Declared __weak (hypothesis): every call to it in the binary is a bl, never a tail
// call, and armcc makes no tail call to a weak reference.
extern "C" __weak void fn_00D94358(UnkTable*, int bit, int on);

extern const u32 lbl_00DF3374[];
extern UnkTable lbl_0108F608;

static inline void setPartColor(void* owner, UnkPart* part, UnkColor c) {
    part->unk08->unk18 = c;
    if (part->unk0C != 0) {
        part->unk0C->unk12 = 3;
    } else {
        fn_00AE6BCC(owner, part);
    }
}

extern "C" void fn_005E86B0(void) {
    UnkGlobal* g = fn_0012580C();
    u32 i;
    g->unk334 = 0;
    g->unk340 = 0;
    // Kept in saved registers across the loop only as u8 locals declared here.
    u8 a = 0xFF;
    u8 v = 0xC3;
    for (i = 0; i < 5; i++) {
        UnkEntry& e = lbl_0108F608.entries[lbl_00DF3374[i]];
        UnkColor c(v, v, v, a);
        UnkModel* m = e.unk4->unk08;
        m->unk38 = c;
        setPartColor(e.unk0, e.unk4->unk14, c);
    }
    fn_00D94358(&lbl_0108F608, 7, 0);
    fn_00D94358(&lbl_0108F608, 8, 0);
    fn_00D94358(&lbl_0108F608, 9, 0);
    fn_00D94358(&lbl_0108F608, 0xB, 0);
    fn_00D94358(&lbl_0108F608, 0xA, 0);
}
