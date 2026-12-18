// Unit 0x005E28BC-0x005E2974 (.text): fn_005E28BC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 82.26 % (placement of the zero of the flag and owner/value registers).

// Unit 0x005E28BC-0x005E2974 (.text): fn_005E28BC, written from the original assembly
// (region batch, 2026-12-18). Names are not proven. NonMatching (82.26 %): the
// original sets `has = 0` after the owner check and keeps owner in r4 and `a` in r12;
// here `mov r3, #0` is hoisted to the entry and owner/a swap registers.

#include "types.h"

extern "C" void fn_005E46C8(void* self, void* arg1, void* arg2, u32 flags);

struct UnkEntry34 {
    u8 pad0[0x34];
    void** unk34;
};

struct UnkEntry38 {
    u8 pad0[0x38];
    void** unk38;
};

struct UnkOwner {
    u8 pad0[0x10];
    u32 unk10;
    UnkEntry34* unk14[16];
    UnkEntry38* unk54[16];
    u8 pad94[0x12C - 0x94];
    u8 unk12C;
};

struct UnkSelf {
    u8 pad0[0x1B8];
    u32 unk1B8 : 5;
    u32 pad1B8 : 27;
    u8 pad1BC[0x1E4 - 0x1BC];
    UnkOwner* unk1E4;
};

static inline void* getA(UnkOwner* o, u32 i) {
    UnkEntry34* e = o->unk14[i];
    if (e != 0 && e->unk34 != 0) {
        return *e->unk34;
    }
    return 0;
}
static inline void* getB(UnkOwner* o, u32 i) {
    void* p = o->unk54[i];
    if (p != 0) p = ((UnkEntry38*)p)->unk38;
    if (p != 0) p = *(void**)p;
    return p;
}
extern "C" void fn_005E28BC(UnkSelf* self, u32 idx) {
    UnkOwner* owner;
    void* a;
    void* b;
    u32 flags;
    u32 has = 0;
    if (self->unk1B8 == idx) {
        return;
    }
    self->unk1B8 = idx;
    owner = self->unk1E4;
    if (owner == 0) return;
    a = getA(owner, idx);
    b = getB(owner, idx);
    if (a != 0) has = 1;
    if ((has | (u32)b) == 0) return;
    flags = 0;
    if (owner->unk10 & 0x10000) {
        if (idx == 4 || idx == 5) {
            flags = 0x40;
        }
    }
    if (owner->unk12C != 0) {
        if (idx == 10) {
            flags |= 0x20;
        }
    }
    fn_005E46C8(self, a, b, flags);
}
